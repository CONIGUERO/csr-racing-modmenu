#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include "hook.h"

#define LOG_TAG "CSRModMenu"
#ifdef __ANDROID__
#include <android/log.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#else
#define LOGI(...) ((void)0)
#define LOGE(...) ((void)0)
#endif

/* Main-panel flag ids must match ModMenu.smali IDS/LABELS order.
 * Old ids 1 (cars), 2 (upgrades) and 5 (instant win toggle) are intentionally
 * unused now; those features were replaced by the Resource Manager and the
 * Instant Progress action button. */
enum {
    FLAG_INFINITE_FUEL = 0,
    FLAG_SUPER_NITROUS = 3,
    FLAG_AUTO_SHIFT = 4,
    FLAG_FIX_DAILY_BATTLE = 6
};

static volatile int g_flags[32];
static volatile int g_numbers[32];
/* Both tracked objects are managed Il2Cpp objects; keep strong GC handles
 * (0 = none) instead of raw pointers so GC collection/movement cannot leave
 * a stale fallback. All handle creation/freeing happens on the Unity main
 * thread (map/event hooks and the main-thread command drain). */
static volatile uint32_t g_instant_map_screen_handle = 0;
static volatile uint32_t g_instant_selected_event_handle = 0;
static volatile int g_instant_map_active = 0;
static volatile int g_initialized = 0;
static volatile int g_dispatch_ready = 0;
static uintptr_t g_base = 0;
static pthread_mutex_t g_init_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t g_patch_mu = PTHREAD_MUTEX_INITIALIZER;
static volatile int g_init_wait_started = 0;

static inline int flag_on(int id) {
    return __atomic_load_n(&g_flags[id], __ATOMIC_ACQUIRE) != 0;
}

/* ------------------------------------------------------------------ */
/* Dynamic raw instruction patch table                                  */
/* ------------------------------------------------------------------ */
typedef struct {
    uint32_t offset;
    uint32_t orig[2];
    uint32_t patched[2];
    int count;
} DynPatch;

static DynPatch g_dyn[] = {
    /* BoostNitrous.HaveBoostNitrous -> mov w0,#1 ; ret */
    { 0x67341cu, { 0xa9be4ff4u, 0xa9017bfdu }, { 0x52800020u, 0xd65f03c0u }, 2 },
    /* RaceCar.Initialise @0x647f68: tbz w0,#0,0x647f94 -> nop.
     * The sole remaining race eligibility gate for super nitrous. Lets the
     * human (w19&1) fall through to ApplySuperNitrous(1.0f); AI still gets
     * factor 0.0f and ApplySuperNitrous returns early. */
    { 0x647f68u, { 0x36000160u, 0 }, { 0xd503201fu, 0 }, 1 },
    /* PlayerProfile.GetTimeUntilNextDailyBattle @0x613e54:
     * b 0x613f80 (return raw negative possible) -> b 0x613f18 (<=0 clamp). */
    { 0x613e54u, { 0x1400004bu, 0 }, { 0x14000031u, 0 }, 1 },
};

static void apply_one_dyn(int idx, int enable) {
    DynPatch *p = &g_dyn[idx];
    if (!g_base) return;
    size_t bytes = (size_t)p->count * 4u;
    uint32_t cur[2] = {0, 0};
    memcpy(cur, (void *)(g_base + p->offset), bytes);
    if (enable) {
        if (memcmp(cur, p->patched, bytes) == 0) return;
        if (memcmp(cur, p->orig, bytes) != 0) {
            LOGE("patch on mismatch at 0x%x: %08x %08x", p->offset, cur[0], cur[1]);
            return;
        }
        mod_patch_words(p->offset, p->patched, (size_t)p->count, NULL);
    } else {
        if (memcmp(cur, p->orig, bytes) == 0) return;
        if (memcmp(cur, p->patched, bytes) != 0) {
            LOGE("patch off mismatch at 0x%x: %08x %08x", p->offset, cur[0], cur[1]);
            return;
        }
        mod_patch_words(p->offset, p->orig, (size_t)p->count, NULL);
    }
}

/* Account+0x64 (SuperNitrous) is part of the saved Account object.  Writing
 * 999 into it and forgetting the previous value made the boost nitrous effect
 * stick forever after the toggle was turned off (and even after restarts).
 * Keep the pre-mod value in a small private sidecar in the app data directory
 * so it survives an app exit while 999 is still saved in the account.  Track
 * the account we touched, remember its pre-mod value and restore it as soon
 * as the flag goes off.  A persisted 999 with no valid sidecar is residue from
 * older builds and is scrubbed back to 0 when the flag is off. */
#define NITRO_SIDECAR_NAME ".csr_modmenu_nitro_original"
#define NITRO_SIDECAR_MAGIC 0x4e525343u /* "CSRN" */
#define NITRO_SIDECAR_VERSION 1u
#define NITRO_SIDECAR_SIZE 16u

static char g_nitro_sidecar_path[512];
static int g_nitro_sidecar_path_valid = 0;
static pthread_mutex_t g_nitro_mu = PTHREAD_MUTEX_INITIALIZER;

static void nitro_put_u32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffu);
    p[1] = (uint8_t)((v >> 8) & 0xffu);
    p[2] = (uint8_t)((v >> 16) & 0xffu);
    p[3] = (uint8_t)((v >> 24) & 0xffu);
}

static uint32_t nitro_get_u32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint32_t nitro_sidecar_checksum(const uint8_t *data, size_t len) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < len; i++) {
        h ^= data[i];
        h *= 16777619u;
    }
    return h;
}

static int nitro_pkg_name_ok(const char *s, size_t len) {
    if (len == 0 || len > 200 || s[0] == '.') return 0;
    int prev_dot = 0;
    for (size_t i = 0; i < len; i++) {
        char c = s[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '_') {
            prev_dot = 0;
        } else if (c == '.') {
            if (prev_dot) return 0;
            prev_dot = 1;
        } else {
            return 0;
        }
    }
    return !prev_dot;
}

/* Resolve the app-private sidecar path from /proc/self/cmdline's first
 * argument (package name, optionally followed by ":process").  Retry on each
 * call until a valid path is found (the files directory may not exist during
 * early startup), then reuse the cached path without re-probing. Callers must
 * hold g_nitro_mu. Failure simply leaves persistence unavailable and callers
 * fall back to in-memory state. */
static int nitro_get_sidecar_path(char *out, size_t out_sz) {
    if (!g_nitro_sidecar_path_valid) {
        char cmd[256];
        int fd = open("/proc/self/cmdline", O_RDONLY | O_CLOEXEC);
        if (fd >= 0) {
            ssize_t n;
            do {
                n = read(fd, cmd, sizeof(cmd) - 1);
            } while (n < 0 && errno == EINTR);
            close(fd);
            if (n > 0) {
                cmd[n] = '\0';
                size_t len = 0;
                while (len < (size_t)n && cmd[len] != '\0' && cmd[len] != ':')
                    len++;
                if (nitro_pkg_name_ok(cmd, len)) {
                    char pkg[201];
                    char dir[512];
                    memcpy(pkg, cmd, len);
                    pkg[len] = '\0';
                    const char *roots[] = { "/data/data", "/data/user/0" };
                    for (size_t i = 0; i < sizeof(roots) / sizeof(roots[0]); i++) {
                        struct stat st;
                        int dn = snprintf(dir, sizeof(dir), "%s/%s/files",
                                          roots[i], pkg);
                        if (dn <= 0 || (size_t)dn >= sizeof(dir)) continue;
                        if (stat(dir, &st) != 0 || !S_ISDIR(st.st_mode)) continue;
                        int pn = snprintf(g_nitro_sidecar_path,
                                          sizeof(g_nitro_sidecar_path),
                                          "%s/%s", dir, NITRO_SIDECAR_NAME);
                        if (pn > 0 && (size_t)pn < sizeof(g_nitro_sidecar_path)) {
                            g_nitro_sidecar_path_valid = 1;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (!g_nitro_sidecar_path_valid) return 0;
    size_t len = strlen(g_nitro_sidecar_path);
    if (len + 1 > out_sz) return 0;
    memcpy(out, g_nitro_sidecar_path, len + 1);
    return 1;
}

static int nitro_sidecar_write_path(const char *path, int32_t value) {
    uint8_t buf[NITRO_SIDECAR_SIZE];
    nitro_put_u32(buf, NITRO_SIDECAR_MAGIC);
    nitro_put_u32(buf + 4, NITRO_SIDECAR_VERSION);
    nitro_put_u32(buf + 8, (uint32_t)value);
    nitro_put_u32(buf + 12, nitro_sidecar_checksum(buf, 12));

    char tmp[560];
    int tn = snprintf(tmp, sizeof(tmp), "%s.tmp.%ld", path, (long)getpid());
    if (tn <= 0 || (size_t)tn >= sizeof(tmp)) return 0;
    int fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (fd < 0) return 0;

    size_t off = 0;
    int ok = 1;
    while (off < sizeof(buf)) {
        ssize_t n = write(fd, buf + off, sizeof(buf) - off);
        if (n < 0) {
            if (errno == EINTR) continue;
            ok = 0;
            break;
        }
        if (n == 0) {
            ok = 0;
            break;
        }
        off += (size_t)n;
    }
    if (ok && fsync(fd) != 0) ok = 0;
    if (close(fd) != 0) ok = 0;
    if (!ok) {
        unlink(tmp);
        return 0;
    }
    if (rename(tmp, path) != 0) {
        unlink(tmp);
        return 0;
    }
    return 1;
}

static int nitro_sidecar_read_path(const char *path, int32_t *out) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return 0;
    struct stat st;
    uint8_t buf[NITRO_SIDECAR_SIZE];
    int ok = 0;
    if (fstat(fd, &st) == 0 && S_ISREG(st.st_mode) &&
        st.st_size == (off_t)NITRO_SIDECAR_SIZE) {
        size_t off = 0;
        while (off < sizeof(buf)) {
            ssize_t n = read(fd, buf + off, sizeof(buf) - off);
            if (n < 0) {
                if (errno == EINTR) continue;
                break;
            }
            if (n == 0) break;
            off += (size_t)n;
        }
        if (off == sizeof(buf) &&
            nitro_get_u32(buf) == NITRO_SIDECAR_MAGIC &&
            nitro_get_u32(buf + 4) == NITRO_SIDECAR_VERSION &&
            nitro_get_u32(buf + 12) == nitro_sidecar_checksum(buf, 12)) {
            *out = (int32_t)nitro_get_u32(buf + 8);
            ok = 1;
        }
    }
    close(fd);
    return ok;
}

static int nitro_sidecar_write(int32_t value) {
    char path[512];
    if (!nitro_get_sidecar_path(path, sizeof(path))) return 0;
    return nitro_sidecar_write_path(path, value);
}

static int nitro_sidecar_read(int32_t *out) {
    char path[512];
    if (!nitro_get_sidecar_path(path, sizeof(path))) return 0;
    return nitro_sidecar_read_path(path, out);
}

static void nitro_sidecar_clear(void) {
    char path[512];
    if (!nitro_get_sidecar_path(path, sizeof(path))) return;
    if (unlink(path) != 0 && errno != ENOENT)
        LOGE("nitro sidecar unlink failed: %d", errno);
}

static void *g_nitro_acct = NULL;
static int32_t g_nitro_original = 0;
static int g_nitro_have_original = 0;
/* Accounts whose legitimate 999 was restored while the flag was off, so the
 * untracked residue scrub does not immediately zero it on the next touch. */
#define NITRO_KEEP999_SLOTS 4
static void *g_nitro_keep999[NITRO_KEEP999_SLOTS];

static int nitro_keep999_has_locked(void *acct) {
    for (int i = 0; i < NITRO_KEEP999_SLOTS; i++)
        if (g_nitro_keep999[i] == acct) return 1;
    return 0;
}

static void nitro_keep999_add_locked(void *acct) {
    if (!acct || nitro_keep999_has_locked(acct)) return;
    for (int i = NITRO_KEEP999_SLOTS - 1; i > 0; i--)
        g_nitro_keep999[i] = g_nitro_keep999[i - 1];
    g_nitro_keep999[0] = acct;
}

static void nitro_keep999_remove_locked(void *acct) {
    for (int i = 0; i < NITRO_KEEP999_SLOTS; i++) {
        if (g_nitro_keep999[i] == acct) {
            for (int j = i; j + 1 < NITRO_KEEP999_SLOTS; j++)
                g_nitro_keep999[j] = g_nitro_keep999[j + 1];
            g_nitro_keep999[NITRO_KEEP999_SLOTS - 1] = NULL;
            return;
        }
    }
}

static void nitro_restore_locked(void) {
    if (g_nitro_acct) {
        volatile int32_t *slot =
            (volatile int32_t *)((char *)g_nitro_acct + 0x64);
        if (*slot == 999) {
            int32_t orig = g_nitro_have_original ? g_nitro_original : 0;
            *slot = orig;
            if (orig == 999)
                nitro_keep999_add_locked(g_nitro_acct);
        }
        nitro_sidecar_clear();
    }
    g_nitro_acct = NULL;
    g_nitro_original = 0;
    g_nitro_have_original = 0;
}

/* g_nitro_mu held. Capture the pre-mod value and persist it before the caller
 * writes 999. On persistence failure keep previous in-memory behavior. */
static void nitro_capture_locked(void *acct, volatile int32_t *slot) {
    int32_t raw = *slot;
    int32_t orig = raw;
    nitro_keep999_remove_locked(acct);
    if (raw == 999) {
        int32_t saved = 0;
        if (nitro_sidecar_read(&saved)) {
            /* Restart with flag on: sidecar holds the real pre-mod value. */
            orig = saved;
        } else if (nitro_sidecar_write(raw)) {
            /* Ambiguous without a sidecar; record 999 so toggle off restores
             * a legitimate 999 instead of zeroing it. */
            orig = raw;
        } else {
            orig = 0;
        }
    } else {
        /* Best effort before 999 is written; failure still tracks in memory. */
        (void)nitro_sidecar_write(raw);
        orig = raw;
    }
    g_nitro_acct = acct;
    g_nitro_original = orig;
    g_nitro_have_original = 1;
}

static void nitro_sync_flag_state(int enable) {
    pthread_mutex_lock(&g_nitro_mu);
    if (!enable)
        nitro_restore_locked();
    pthread_mutex_unlock(&g_nitro_mu);
}

static void nitro_touch_account(void *acct) {
    pthread_mutex_lock(&g_nitro_mu);
    volatile int32_t *slot = (volatile int32_t *)((char *)acct + 0x64);
    if (flag_on(FLAG_SUPER_NITROUS)) {
        if (g_nitro_acct != acct) {
            if (g_nitro_acct)
                nitro_restore_locked();
            nitro_capture_locked(acct, slot);
        }
        if (*slot != 999)
            *slot = 999;
    } else if (g_nitro_acct == acct) {
        nitro_restore_locked();
    } else if (*slot == 999) {
        if (!nitro_keep999_has_locked(acct)) {
            int32_t saved = 0;
            if (nitro_sidecar_read(&saved)) {
                *slot = saved;
                nitro_sidecar_clear();
                if (saved == 999)
                    nitro_keep999_add_locked(acct);
            } else {
                *slot = 0; /* legacy residue with no valid sidecar */
                nitro_sidecar_clear();
            }
        }
    } else {
        nitro_keep999_remove_locked(acct);
    }
    pthread_mutex_unlock(&g_nitro_mu);
}

static void apply_flag_patches(void) {
    pthread_mutex_lock(&g_patch_mu);
    int nitro = flag_on(FLAG_SUPER_NITROUS);
    apply_one_dyn(0, nitro); /* HaveBoostNitrous */
    apply_one_dyn(1, nitro); /* RaceCar.Initialise eligibility gate */
    apply_one_dyn(2, flag_on(FLAG_FIX_DAILY_BATTLE)); /* Daily Battle clock clamp */
    nitro_sync_flag_state(nitro);
    pthread_mutex_unlock(&g_patch_mu);
}

/* ------------------------------------------------------------------ */
/* Resource Manager state and main-thread command queue                */
/* ------------------------------------------------------------------ */
/* Return codes shared by Resource Manager actions and the async command
 * dispatcher. Action codes are passed through by rm_dispatch_sync() and
 * nativeInstantProgress() to ModMenu.smali; dispatch/infrastructure codes
 * must never collide with them.
 *
 * Values checked by ModMenu.smali:
 *   nativeInstantProgress() == 0             -> "win awarded"
 *   nativeInstantProgress() == -1            -> "select an event..."
 *   nativeInstantProgress() == -4            -> "finish current screen/cutscene"
 *   callNativeInstantProgress() catch (Throwable) -> -10
 * Any other non-zero value falls through to the generic "event data
 * unavailable" status message, while success checks only test for zero.
 *
 * Action results (unchanged; also returned for direct/queued execution):
 *   RM_RC_OK                   0  success
 *   RM_RC_ACTION_INVALID      -1  bad index/type, unknown op, or no selected
 *                                 event (instant progress)
 *   RM_RC_ACTION_NO_PROFILE   -2  no active profile / player data
 *   RM_RC_ACTION_NO_TARGET    -3  no owned/selected car, or RaceEventInfo /
 *                                 synthetic results allocation missing
 *   RM_RC_ACTION_BLOCKED      -4  instant progress: not on main map or a
 *                                 cutscene/screen is active; set upgrade:
 *                                 upgrade status write failed
 *
 * Dispatcher/infrastructure results (all distinct from action results):
 *   RM_RC_DISPATCH_NOT_READY       -10  Unity ScreenManager.LateUpdate
 *                                       dispatch hook not installed /
 *                                       native initialization not ready
 *   RM_RC_DISPATCH_INIT_FAILED     -11  monotonic condition variable could
 *                                       not be initialized
 *   RM_RC_DISPATCH_NO_SLOTS        -12  all command slots busy
 *   RM_RC_DISPATCH_TIMEOUT_QUEUED  -13  command never started before deadline
 *   RM_RC_DISPATCH_TIMEOUT_RUNNING -14  command started but did not finish
 *                                       before deadline (slot abandoned)
 *   RM_RC_DISPATCH_CLOCK_FAILED    -15  clock_gettime(CLOCK_MONOTONIC) failed
 */
enum {
    RM_RC_OK = 0,
    RM_RC_ACTION_INVALID = -1,
    RM_RC_ACTION_NO_PROFILE = -2,
    RM_RC_ACTION_NO_TARGET = -3,
    RM_RC_ACTION_BLOCKED = -4,
    RM_RC_DISPATCH_NOT_READY = -10,
    RM_RC_DISPATCH_INIT_FAILED = -11,
    RM_RC_DISPATCH_NO_SLOTS = -12,
    RM_RC_DISPATCH_TIMEOUT_QUEUED = -13,
    RM_RC_DISPATCH_TIMEOUT_RUNNING = -14,
    RM_RC_DISPATCH_CLOCK_FAILED = -15
};

#define RM_MAX_CARS 512
#define RM_UPGRADE_COUNT 7

typedef struct {
    void *key_ptr;
    char display[192];
    char key[96];
    int tier;
} RmCar;

static RmCar g_cars[RM_MAX_CARS];
static int g_car_count = 0;
static volatile int g_cars_built = 0;
static volatile int g_state_valid = 0;
static volatile int g_car_owned[RM_MAX_CARS];
static volatile int g_upg_levels[8];
static char g_selected_name[192] = "None";
static char g_selected_key[96] = "";
static pthread_mutex_t g_selected_mu = PTHREAD_MUTEX_INITIALIZER;

enum {
    OP_NONE = 0,
    OP_REFRESH_CARS,
    OP_GIVE_CAR,
    OP_REVOKE_CAR,
    OP_GIVE_ALL_CARS,
    OP_REVOKE_ALL_CARS,
    OP_SET_UPGRADE_LEVEL,
    OP_GIVE_ALL_UPGRADES,
    OP_REVOKE_ALL_UPGRADES,
    OP_GIVE_ALL_CARS_UPGRADES,
    OP_REVOKE_ALL_CARS_UPGRADES,
    OP_INSTANT_PROGRESS,
    OP_APPLY_FLAG_PATCHES
};

#define CMD_SLOTS 8
typedef struct {
    volatile int state; /* 0 free, 1 queued, 2 running, 3 done, 4 abandoned */
    int op;
    int a0;
    int a1;
    int result;
    int rc;
} Cmd;

static Cmd g_cmds[CMD_SLOTS];
static pthread_mutex_t g_cmd_mu = PTHREAD_MUTEX_INITIALIZER;
/* Initialized exactly once through ensure_cmd_cv() before any wait or
 * broadcast, with CLOCK_MONOTONIC so timedwait deadlines are immune to wall
 * clock changes. Deliberately not statically initialized: every access must go
 * through ensure_cmd_cv() so the configured clock and the wait deadline clock
 * cannot disagree. */
static pthread_cond_t g_cmd_cv;
static pthread_once_t g_cmd_cv_once = PTHREAD_ONCE_INIT;
static int g_cmd_cv_ready = 0;
static volatile int g_has_pending = 0;
static volatile int g_unity_tid = 0;
static __thread int tl_is_unity = 0;
static __thread int tl_in_drain = 0;

static int current_tid(void) {
    return (int)syscall(__NR_gettid);
}

static void cmd_cv_init_once(void) {
    pthread_condattr_t attr;
    int rc = pthread_condattr_init(&attr);
    if (rc == 0) {
        rc = pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
        if (rc == 0)
            rc = pthread_cond_init(&g_cmd_cv, &attr);
        pthread_condattr_destroy(&attr);
    }
    if (rc == 0) {
        __atomic_store_n(&g_cmd_cv_ready, 1, __ATOMIC_RELEASE);
    } else {
        __atomic_store_n(&g_cmd_cv_ready, 0, __ATOMIC_RELEASE);
        LOGE("cmd condvar init (CLOCK_MONOTONIC) failed rc=%d; dispatch disabled", rc);
    }
}

/* Safe to call from both drain_commands (broadcast) and rm_dispatch_sync
 * (timedwait): pthread_once publishes either the initialized monotonic condvar
 * or the failure flag before either path touches g_cmd_cv. */
static int ensure_cmd_cv(void) {
    pthread_once(&g_cmd_cv_once, cmd_cv_init_once);
    return __atomic_load_n(&g_cmd_cv_ready, __ATOMIC_ACQUIRE) != 0;
}

/* ------------------------------------------------------------------ */
/* IL2CPP / game helpers (all called on the Unity main thread)         */
/* ------------------------------------------------------------------ */
static void *il2_fn(uint32_t off) {
    return (void *)(g_base + (uintptr_t)off);
}

/* IL2CPP GC handle API (libil2cpp 5.1.5, verified against libil2cpp.so).
 * il2cpp_gchandle_new(obj, pinned=0) returns 0 on failure; handle 0 is null. */
static uint32_t il2_gchandle_new(void *obj, int pinned) {
    if (!obj || !g_base) return 0;
    typedef uint32_t (*NewFn)(void *, uint32_t);
    return ((NewFn)il2_fn(0x11b58acu))(obj, pinned ? 1u : 0u);
}

static void *il2_gchandle_get_target(uint32_t handle) {
    if (!handle || !g_base) return NULL;
    typedef void *(*GetTargetFn)(uint32_t);
    return ((GetTargetFn)il2_fn(0x11b58bcu))(handle);
}

static void il2_gchandle_free(uint32_t handle) {
    if (!handle || !g_base) return;
    typedef void (*FreeFn)(uint32_t);
    ((FreeFn)il2_fn(0x11b58c0u))(handle);
}

/* Publish a strong handle for obj into *slot, then free the previous handle.
 * Must only be called on the Unity main thread. */
static int instant_replace_gchandle(volatile uint32_t *slot, void *obj,
                                    const char *what) {
    if (!obj || !g_base) return -1;
    uint32_t old = __atomic_load_n(slot, __ATOMIC_ACQUIRE);
    if (old && il2_gchandle_get_target(old) == obj)
        return 0;
    uint32_t fresh = il2_gchandle_new(obj, 0);
    if (!fresh) {
        LOGE("instant progress: gchandle_new failed for %s obj=%p",
             what ? what : "?", obj);
        uint32_t stale = __atomic_exchange_n(slot, 0, __ATOMIC_ACQ_REL);
        if (stale) il2_gchandle_free(stale);
        return -1;
    }
    uint32_t prev = __atomic_exchange_n(slot, fresh, __ATOMIC_ACQ_REL);
    if (prev && prev != fresh) il2_gchandle_free(prev);
    return 0;
}

/* Clear a tracked handle. Unity main thread only. */
static void instant_clear_gchandle(volatile uint32_t *slot) {
    uint32_t old = __atomic_exchange_n(slot, 0, __ATOMIC_ACQ_REL);
    if (old) il2_gchandle_free(old);
}

/* Resolve the currently published handle. Unity main thread only. */
static void *instant_gchandle_target(volatile uint32_t *slot) {
    uint32_t handle = __atomic_load_n(slot, __ATOMIC_ACQUIRE);
    if (!handle || !g_base) return NULL;
    return il2_gchandle_get_target(handle);
}

/* IL2CPP metadata usage cells hold a pointer to a slot containing Il2CppClass*. */
static void *il2_class_from_cell(uint32_t off) {
    void **slot = *(void ***)(g_base + (uintptr_t)off);
    if (!slot) return NULL;
    return *slot;
}

static void *il2_new_object(uint32_t class_cell_off) {
    void *klass = il2_class_from_cell(class_cell_off);
    if (!klass) return NULL;
    typedef void *(*NewObjFn)(void *);
    return ((NewObjFn)il2_fn(0x11ca368u))(klass);
}

static void *rm_get_manager(void) {
    typedef void *(*Fn)(void *);
    return ((Fn)il2_fn(0x854be4u))(NULL);
}

static void *rm_get_profile(void) {
    void *mgr = rm_get_manager();
    if (!mgr) return NULL;
    return *(void **)((char *)mgr + 0x18);
}

static void *rm_get_car_db(void) {
    uintptr_t cell = *(uintptr_t *)(g_base + 0x1854f18u);
    if (cell < 0x10000u) return NULL;
    void *klass = *(void **)cell;
    if (!klass) return NULL;
    void *sf = *(void **)((char *)klass + 0xa0);
    if (!sf) return NULL;
    return *(void **)sf;
}

static int il2_str_len(void *s) {
    if (!s) return 0;
    int n = *(int *)((char *)s + 0x10);
    if (n < 0 || n > 4096) return 0;
    return n;
}

static int il2_str_eq(void *a, void *b) {
    if (a == b) return a != NULL;
    if (!a || !b) return 0;
    int la = *(int *)((char *)a + 0x10);
    int lb = *(int *)((char *)b + 0x10);
    if (la != lb || la < 0 || la > 4096) return 0;
    return memcmp((char *)a + 0x14, (char *)b + 0x14, (size_t)la * 2) == 0;
}

/* Convert an IL2CPP Il2CppString* to Modified UTF-8 (safe for JNI NewStringUTF). */
static void copy_il2str_mutf8(void *s, char *out, size_t cap) {
    if (!out || cap == 0) return;
    out[0] = 0;
    if (!s) return;
    int n = il2_str_len(s);
    if (n > 256) n = 256;
    const uint16_t *p = (const uint16_t *)((char *)s + 0x14);
    size_t o = 0;
    for (int i = 0; i < n; i++) {
        uint32_t c = p[i];
        if (c == 0) {
            if (o + 2 >= cap) break;
            out[o++] = (char)0xC0;
            out[o++] = (char)0x80;
        } else if (c < 0x80) {
            if (o + 1 >= cap) break;
            out[o++] = (char)c;
        } else if (c < 0x800) {
            if (o + 2 >= cap) break;
            out[o++] = (char)(0xC0 | (c >> 6));
            out[o++] = (char)(0x80 | (c & 0x3F));
        } else {
            if (o + 3 >= cap) break;
            out[o++] = (char)(0xE0 | (c >> 12));
            out[o++] = (char)(0x80 | ((c >> 6) & 0x3F));
            out[o++] = (char)(0x80 | (c & 0x3F));
        }
    }
    out[o] = 0;
}

static int il2_list_size(void *list) {
    if (!list) return 0;
    int n = *(int *)((char *)list + 0x18);
    if (n < 0) return 0;
    return n;
}

static void **il2_list_items(void *list) {
    if (!list) return NULL;
    void *arr = *(void **)((char *)list + 0x10);
    if (!arr) return NULL;
    return (void **)((char *)arr + 0x20);
}

static void *il2_list_get(void *list, int i) {
    void **items = il2_list_items(list);
    int n = il2_list_size(list);
    if (!items || i < 0 || i >= n) return NULL;
    return items[i];
}

static void rm_list_clear(void *list) {
    if (!list) return;
    void **items = il2_list_items(list);
    int *szp = (int *)((char *)list + 0x18);
    int *ver = (int *)((char *)list + 0x1c);
    if (!items || !szp) return;
    int n = *szp;
    if (n < 0) n = 0;
    for (int i = 0; i < n; i++) items[i] = NULL;
    *szp = 0;
    if (ver) (*ver)++;
}

/* key_offset >= 0: element's string pointer lives at elem + key_offset.
 * key_offset < 0: element itself is an Il2CppString*. */
static void rm_list_remove_key(void *list, void *key, int key_offset) {
    if (!list || !key) return;
    void **items = il2_list_items(list);
    int *szp = (int *)((char *)list + 0x18);
    int *ver = (int *)((char *)list + 0x1c);
    if (!items || !szp) return;
    int n = *szp;
    if (n < 0) return;
    int i = 0;
    while (i < n) {
        void *elem = items[i];
        void *k = NULL;
        if (elem) {
            if (key_offset >= 0) k = *(void **)((char *)elem + key_offset);
            else k = elem;
        }
        if (elem && il2_str_eq(k, key)) {
            for (int j = i; j < n - 1; j++) items[j] = items[j + 1];
            n--;
            items[n] = NULL;
            if (ver) (*ver)++;
        } else {
            i++;
        }
    }
    *szp = n;
}

static void *rm_find_owned_car(void *pd, void *key) {
    if (!pd || !key) return NULL;
    void *list = *(void **)((char *)pd + 0x2a8);
    int n = il2_list_size(list);
    void **items = il2_list_items(list);
    if (!items) return NULL;
    for (int i = 0; i < n; i++) {
        void *car = items[i];
        if (!car) continue;
        void *k = *(void **)((char *)car + 0x10);
        if (il2_str_eq(k, key)) return car;
    }
    return NULL;
}

static int rm_owns_key(void *pd, void *key) {
    return rm_find_owned_car(pd, key) != NULL;
}

static void *rm_get_default_key(void) {
    void *db = rm_get_car_db();
    if (db) {
        void *info = *(void **)((char *)db + 0x20);
        if (info) {
            void *key = *(void **)((char *)info + 0x18);
            if (key) return key;
        }
    }
    uintptr_t p = *(uintptr_t *)(g_base + 0x1956b28u);
    if (p >= 0x10000u) return (void *)p;
    return NULL;
}

/* Dictionary<int, CarUpgradeStatus> internal layout (verified from the
 * game's get_Item 0xff1b7c):
 *   dict+0x10 = buckets int array
 *   dict+0x18 = entries (hash/next) int pairs
 *   dict+0x20 = keys int array
 *   dict+0x28 = values CarUpgradeStatus* array
 * Arrays: length at +0x18, data at +0x20. Reading the keys/values arrays
 * directly avoids generic get_Item (which throws on missing keys). */
static int rm_get_upgrade_arrays(void *car, void **out_keys, void **out_vals, int *out_cap) {
    if (!car) return 0;
    void *dict = *(void **)((char *)car + 0x18);
    if (!dict) return 0;
    void *keys = *(void **)((char *)dict + 0x20);
    void *vals = *(void **)((char *)dict + 0x28);
    if (!keys || !vals) return 0;
    int cap = *(int *)((char *)vals + 0x18);
    int kcap = *(int *)((char *)keys + 0x18);
    if (cap <= 0 || kcap <= 0) return 0;
    if (cap > kcap) cap = kcap;
    if (cap > 64) cap = 64;
    if (out_keys) *out_keys = keys;
    if (out_vals) *out_vals = vals;
    if (out_cap) *out_cap = cap;
    return 1;
}

static void *rm_get_status(void *car, int type) {
    void *keys = NULL, *vals = NULL;
    int cap = 0;
    if (!rm_get_upgrade_arrays(car, &keys, &vals, &cap)) return NULL;
    for (int i = 0; i < cap; i++) {
        int key = *(int *)((char *)keys + 0x20 + i * 4);
        if (key != type) continue;
        return *(void **)((char *)vals + 0x20 + i * 8);
    }
    return NULL;
}

static int rm_clamp5(int v) {
    if (v < 0) return 0;
    if (v > 5) return 5;
    return v;
}

static int rm_set_status_level(void *car, int type, int level, int evo) {
    void *st = rm_get_status(car, type);
    if (!st) return 0;
    uint8_t l = (uint8_t)rm_clamp5(level);
    uint8_t e = (uint8_t)rm_clamp5(evo);
    ((uint8_t *)st)[0x10] = l; /* levelOwned */
    ((uint8_t *)st)[0x11] = l; /* levelFitted */
    ((uint8_t *)st)[0x12] = e; /* evoOwned */
    return 1;
}

/* Set every existing CarUpgradeStatus value for a car without key lookups. */
static int rm_set_all_statuses_for_car(void *car, int level, int evo) {
    void *keys = NULL, *vals = NULL;
    int cap = 0;
    if (!rm_get_upgrade_arrays(car, &keys, &vals, &cap)) return 0;
    uint8_t l = (uint8_t)rm_clamp5(level);
    uint8_t e = (uint8_t)rm_clamp5(evo);
    int n = 0;
    for (int i = 0; i < cap; i++) {
        void *st = *(void **)((char *)vals + 0x20 + i * 8);
        if (!st) continue;
        ((uint8_t *)st)[0x10] = l;
        ((uint8_t *)st)[0x11] = l;
        ((uint8_t *)st)[0x12] = e;
        n++;
    }
    return n;
}

static void *rm_get_selected_owned_car(void *profile) {
    if (!profile) return NULL;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return NULL;
    void *sel = *(void **)((char *)pd + 0x2a0);
    if (!sel) return NULL;
    return rm_find_owned_car(pd, sel);
}

static void rm_request_save(void) {
    void *mgr = rm_get_manager();
    if (!mgr) return;
    typedef void (*Fn)(void *, uint64_t);
    ((Fn)il2_fn(0x855d28u))(mgr, 0);
}

static void rm_refresh_current_physics(void) {
    void *profile = rm_get_profile();
    if (!profile) return;
    typedef void (*Fn)(void *, uint64_t);
    ((Fn)il2_fn(0x61837cu))(profile, 0);
}

/* Recalculate one owned car's CurrentPPIndex (+0xa4) and
 * TightLoopQuarterMileTime (+0xa8) without mutating ProfileData's persisted
 * CurrentlySelectedCarDBKey (+0x2a0).
 *
 * Verified call path from libil2cpp.so:
 *   PlayerProfile.GetUpgradeSetupForCar 0x618124(profile, car, 0)
 *     -> allocates a temporary CarUpgradeSetup and copies this car's
 *        levelFitted/levelOwned upgrade statuses (uses x1=car; no selection
 *        change, no profile+0x38 write).
 *   CarStatsCalculator.Instance 0x835b90() -> calc*
 *   CarStatsCalculator.CalculateStatsForHumanCarWithUpgradeSetup 0x836124
 *     (calc, setup, 0) computes physics into calc+0x40 (PP int at +0x7c) and
 *     the PP detail object into calc+0x68 (quarter-mile float at +0x30).
 *     Its tail branch to SetPerformancePotentialStats 0x74a6b0 copies those
 *     values to GetCurrentCar(profile)+0xa4/+0xa8 (the real selected car) when
 *     profile manager is non-null.
 * Snapshot the selected car's two PP cache fields and restore them after the
 * call so a different car's stats never linger there, then publish the
 * computed values on the target owned car directly. Never touches the
 * selected-car key, so a managed abort cannot corrupt profile selection.
 * Callers still refresh the real current car once after the loop. */
static void rm_recalc_owned_car_pp(void *profile, void *car) {
    if (!profile || !car) return;
    typedef void *(*GetCurrentCarFn)(void *, uint64_t);
    void *sel_car = ((GetCurrentCarFn)il2_fn(0x60cf78u))(profile, 0);
    int saved_pp = 0;
    uint32_t saved_qm_bits = 0;
    if (sel_car) {
        saved_pp = *(int *)((char *)sel_car + 0xa4);
        saved_qm_bits = *(uint32_t *)((char *)sel_car + 0xa8);
    }
    typedef void *(*GetUpgradeSetupFn)(void *, void *, uint64_t);
    void *setup = ((GetUpgradeSetupFn)il2_fn(0x618124u))(profile, car, 0);
    typedef void *(*GetCalcFn)(uint64_t, uint64_t);
    void *calc = ((GetCalcFn)il2_fn(0x835b90u))(0, 0);
    if (setup && calc) {
        typedef void (*CalcFn)(void *, void *, uint64_t);
        ((CalcFn)il2_fn(0x836124u))(calc, setup, 0);
    }
    if (sel_car) {
        *(int *)((char *)sel_car + 0xa4) = saved_pp;
        *(uint32_t *)((char *)sel_car + 0xa8) = saved_qm_bits;
    }
    if (setup && calc) {
        void *phys = *(void **)((char *)calc + 0x40);
        void *perf = *(void **)((char *)calc + 0x68);
        if (phys && perf) {
            int pp = *(int *)((char *)phys + 0x7c);
            uint32_t qm_bits = *(uint32_t *)((char *)perf + 0x30);
            *(int *)((char *)car + 0xa4) = pp;
            *(uint32_t *)((char *)car + 0xa8) = qm_bits;
        }
    }
}

/* Rebuilding the active CarSelectScreen ("My Cars") item list refreshes its
 * PP labels after upgrades. Defer it to the end of CarSelectScreen.Update so
 * it never runs while an item child Update is mid-frame via Time.deltaTime. */
static volatile int g_refresh_car_select = 0;

static void rm_rebuild_car_select_screen(void *screen) {
    if (!screen) return;
    typedef uint32_t (*GetSelIdxFn)(void *, uint64_t);
    uint32_t idx = ((GetSelIdxFn)il2_fn(0x74ec04u))(screen, 0);
    typedef void (*RebuildFn)(void *, uint32_t);
    ((RebuildFn)il2_fn(0x74f8b0u))(screen, idx);
}

static void rm_request_car_select_refresh(void) {
    __atomic_store_n(&g_refresh_car_select, 1, __ATOMIC_RELEASE);
}

static void rm_select_key(void *profile, void *key) {
    if (!profile || !key) return;
    typedef void (*SetKeyFn)(void *, void *, uint64_t);
    ((SetKeyFn)il2_fn(0x611f58u))(profile, key, 0);
    rm_refresh_current_physics();
    typedef void *(*GetUiFn)(void *);
    void *ui = ((GetUiFn)il2_fn(0x72f5e4u))(NULL);
    if (ui) {
        typedef void (*SetUiKeyFn)(void *, void *, uint64_t);
        ((SetUiKeyFn)il2_fn(0x72f634u))(ui, key, 0);
    }
}

static void rm_clear_last_acquired(void *profile) {
    if (!profile) return;
    typedef void (*Fn)(void *, uint64_t);
    ((Fn)il2_fn(0x618b30u))(profile, 0);
}

static int rm_build_car_cache(void) {
    void *db = rm_get_car_db();
    if (!db) return -1;
    typedef void *(*GetAllCarsFn)(void *, uint64_t);
    void *list = ((GetAllCarsFn)il2_fn(0x684524u))(db, 0);
    if (!list) return -2;
    int n = il2_list_size(list);
    if (n <= 0) {
        g_car_count = 0;
        g_cars_built = 0;
        return 0;
    }
    if (n > RM_MAX_CARS) n = RM_MAX_CARS;
    typedef void *(*NiceNameFn)(void *, void *, uint64_t);
    NiceNameFn nice = (NiceNameFn)il2_fn(0x68d9fcu);
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        void *info = il2_list_get(list, i);
        if (!info) continue;
        void *key = *(void **)((char *)info + 0x18);
        if (!key) continue;
        RmCar *c = &g_cars[cnt];
        memset(c, 0, sizeof(*c));
        c->key_ptr = key;
        c->tier = *(int *)((char *)info + 0x70);
        copy_il2str_mutf8(key, c->key, sizeof(c->key));
        void *nm = nice(db, key, 0);
        if (nm) copy_il2str_mutf8(nm, c->display, sizeof(c->display));
        if (c->display[0] == 0 || strncmp(c->display, "TEXT_", 5) == 0)
            snprintf(c->display, sizeof(c->display), "%s", c->key);
        cnt++;
    }
    g_car_count = cnt;
    g_cars_built = (cnt > 0) ? 1 : 0;
    return 0;
}

static void rm_refresh_owned_and_selected(void) {
    for (int i = 0; i < g_car_count; i++)
        __atomic_store_n(&g_car_owned[i], 0, __ATOMIC_RELAXED);

    void *profile = rm_get_profile();
    void *pd = profile ? *(void **)((char *)profile + 0x18) : NULL;
    void *sel = NULL;
    void *sel_owned = NULL;

    if (pd) {
        void *list = *(void **)((char *)pd + 0x2a8);
        int n = il2_list_size(list);
        void **items = il2_list_items(list);
        if (items) {
            for (int i = 0; i < n; i++) {
                void *car = items[i];
                if (!car) continue;
                void *k = *(void **)((char *)car + 0x10);
                if (!k) continue;
                for (int j = 0; j < g_car_count; j++) {
                    if (il2_str_eq(k, g_cars[j].key_ptr)) {
                        __atomic_store_n(&g_car_owned[j], 1, __ATOMIC_RELAXED);
                        break;
                    }
                }
            }
        }
        sel = *(void **)((char *)pd + 0x2a0);
        if (sel) sel_owned = rm_find_owned_car(pd, sel);
    }

    char sel_key[96] = "";
    char sel_name[192] = "None";
    if (sel) {
        copy_il2str_mutf8(sel, sel_key, sizeof(sel_key));
        int found = -1;
        for (int j = 0; j < g_car_count; j++) {
            if (il2_str_eq(sel, g_cars[j].key_ptr)) {
                found = j;
                break;
            }
        }
        if (found >= 0) {
            snprintf(sel_name, sizeof(sel_name), "%s", g_cars[found].display);
        } else {
            copy_il2str_mutf8(sel, sel_name, sizeof(sel_name));
            if (sel_name[0] == 0)
                snprintf(sel_name, sizeof(sel_name), "None");
        }
    } else {
        snprintf(sel_name, sizeof(sel_name), "None");
        sel_key[0] = 0;
    }
    pthread_mutex_lock(&g_selected_mu);
    memcpy(g_selected_name, sel_name, sizeof(g_selected_name));
    memcpy(g_selected_key, sel_key, sizeof(g_selected_key));
    pthread_mutex_unlock(&g_selected_mu);

    for (int t = 0; t < 8; t++)
        __atomic_store_n(&g_upg_levels[t], 0, __ATOMIC_RELAXED);
    if (sel_owned) {
        for (int t = 0; t < RM_UPGRADE_COUNT; t++) {
            void *st = rm_get_status(sel_owned, t);
            if (!st) continue;
            int lvl = ((uint8_t *)st)[0x10];
            int fit = ((uint8_t *)st)[0x11];
            if (fit > lvl) lvl = fit;
            if (lvl > 5) lvl = 5;
            __atomic_store_n(&g_upg_levels[t], lvl, __ATOMIC_RELAXED);
        }
    }
    __atomic_store_n(&g_state_valid, 1, __ATOMIC_RELEASE);
}

/* ------------------------------------------------------------------ */
/* Resource Manager actions (always execute on Unity main thread)      */
/* ------------------------------------------------------------------ */
static int rm_refresh_cars_action(void) {
    if (!g_cars_built || g_car_count <= 0)
        rm_build_car_cache();
    rm_refresh_owned_and_selected();
    return 0;
}

static int rm_give_car_action(int idx) {
    if (!g_cars_built && g_car_count <= 0)
        rm_build_car_cache();
    if (idx < 0 || idx >= g_car_count) return RM_RC_ACTION_INVALID;
    void *key = g_cars[idx].key_ptr;
    if (!key) return RM_RC_ACTION_INVALID;
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return RM_RC_ACTION_NO_PROFILE;

    if (!rm_owns_key(pd, key)) {
        typedef void (*GiveCarFn)(void *, void *, int, int, void *);
        ((GiveCarFn)il2_fn(0x618ba0u))(profile, key, 0, 0, NULL);
        void *newcars = *(void **)((char *)pd + 0x2b8);
        rm_list_remove_key(newcars, key, -1);
        void *last = *(void **)((char *)profile + 0x40);
        if (il2_str_eq(last, key))
            rm_clear_last_acquired(profile);
        void *sel = *(void **)((char *)pd + 0x2a0);
        if (!sel || !rm_owns_key(pd, sel))
            rm_select_key(profile, key);
    }
    rm_refresh_owned_and_selected();
    rm_request_save();
    return 0;
}

static int rm_revoke_car_action(int idx) {
    if (!g_cars_built && g_car_count <= 0)
        rm_build_car_cache();
    if (idx < 0 || idx >= g_car_count) return RM_RC_ACTION_INVALID;
    void *key = g_cars[idx].key_ptr;
    if (!key) return RM_RC_ACTION_INVALID;
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return RM_RC_ACTION_NO_PROFILE;

    void *cars = *(void **)((char *)pd + 0x2a8);
    rm_list_remove_key(cars, key, 0x10);
    void *newcars = *(void **)((char *)pd + 0x2b8);
    rm_list_remove_key(newcars, key, -1);
    void *last = *(void **)((char *)profile + 0x40);
    if (il2_str_eq(last, key))
        rm_clear_last_acquired(profile);

    void *sel = *(void **)((char *)pd + 0x2a0);
    if (il2_str_eq(sel, key) || !sel || !rm_owns_key(pd, sel)) {
        void *newKey = NULL;
        int bestPP = -1;
        void *list = *(void **)((char *)pd + 0x2a8);
        int n = il2_list_size(list);
        void **items = il2_list_items(list);
        if (items) {
            for (int i = 0; i < n; i++) {
                void *car = items[i];
                if (!car) continue;
                int pp = *(int *)((char *)car + 0xa4);
                if (pp > bestPP) {
                    bestPP = pp;
                    newKey = *(void **)((char *)car + 0x10);
                }
            }
        }
        if (!newKey) newKey = rm_get_default_key();
        if (newKey) rm_select_key(profile, newKey);
    }
    rm_refresh_owned_and_selected();
    rm_request_save();
    return 0;
}

static int rm_give_all_cars_action(void) {
    if (!g_cars_built && g_car_count <= 0)
        rm_build_car_cache();
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return RM_RC_ACTION_NO_PROFILE;
    int gave = 0;
    for (int i = 0; i < g_car_count; i++) {
        void *key = g_cars[i].key_ptr;
        if (!key) continue;
        if (!rm_owns_key(pd, key)) {
            typedef void (*GiveCarFn)(void *, void *, int, int, void *);
            ((GiveCarFn)il2_fn(0x618ba0u))(profile, key, 0, 0, NULL);
            void *newcars = *(void **)((char *)pd + 0x2b8);
            rm_list_remove_key(newcars, key, -1);
            gave = 1;
            /* pd may have been refreshed? GiveCar does not replace list objects. */
        }
    }
    if (gave) rm_clear_last_acquired(profile);
    void *sel = *(void **)((char *)pd + 0x2a0);
    if (!sel || !rm_owns_key(pd, sel)) {
        void *list = *(void **)((char *)pd + 0x2a8);
        int n = il2_list_size(list);
        void **items = il2_list_items(list);
        if (items && n > 0) {
            int bestPP = -1;
            void *newKey = NULL;
            for (int i = 0; i < n; i++) {
                void *car = items[i];
                if (!car) continue;
                int pp = *(int *)((char *)car + 0xa4);
                if (pp > bestPP) {
                    bestPP = pp;
                    newKey = *(void **)((char *)car + 0x10);
                }
            }
            if (newKey) rm_select_key(profile, newKey);
        }
    }
    rm_refresh_owned_and_selected();
    rm_request_save();
    return 0;
}

static int rm_revoke_all_cars_action(void) {
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return RM_RC_ACTION_NO_PROFILE;
    void *cars = *(void **)((char *)pd + 0x2a8);
    rm_list_clear(cars);
    void *newcars = *(void **)((char *)pd + 0x2b8);
    rm_list_clear(newcars);
    rm_clear_last_acquired(profile);
    void *def = rm_get_default_key();
    if (def) rm_select_key(profile, def);
    else rm_refresh_current_physics();
    rm_refresh_owned_and_selected();
    rm_request_save();
    return 0;
}

static int rm_set_upgrade_level_action(int type, int level) {
    if (type < 0 || type >= RM_UPGRADE_COUNT) return RM_RC_ACTION_INVALID;
    int lvl = rm_clamp5(level);
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *car = rm_get_selected_owned_car(profile);
    if (!car) return RM_RC_ACTION_NO_TARGET;
    if (!rm_set_status_level(car, type, lvl, lvl)) return RM_RC_ACTION_BLOCKED;
    rm_refresh_current_physics();
    rm_request_car_select_refresh();
    rm_request_save();
    rm_refresh_owned_and_selected();
    return 0;
}

static int rm_apply_all_upgrades_action(int level) {
    int lvl = rm_clamp5(level);
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *car = rm_get_selected_owned_car(profile);
    if (!car) return RM_RC_ACTION_NO_TARGET;
    rm_set_all_statuses_for_car(car, lvl, lvl);
    rm_refresh_current_physics();
    rm_request_car_select_refresh();
    rm_request_save();
    rm_refresh_owned_and_selected();
    return 0;
}

static int rm_apply_all_cars_upgrades_action(int level) {
    int lvl = rm_clamp5(level);
    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return RM_RC_ACTION_NO_PROFILE;
    void *list = *(void **)((char *)pd + 0x2a8);
    int n = il2_list_size(list);
    void **items = il2_list_items(list);
    void *sel_key = *(void **)((char *)pd + 0x2a0);
    int cars_changed = 0, statuses_changed = 0, pp_recalc = 0;
    if (items) {
        for (int i = 0; i < n; i++) {
            void *car = items[i];
            if (!car) continue;
            int cnt = rm_set_all_statuses_for_car(car, lvl, lvl);
            if (cnt > 0) {
                cars_changed++;
                statuses_changed += cnt;
            }
            void *key = *(void **)((char *)car + 0x10);
            if (key && !il2_str_eq(key, sel_key)) {
                rm_recalc_owned_car_pp(profile, car);
                pp_recalc++;
            }
        }
    }
    LOGI("all-cars upgrades level=%d cars=%d statuses=%d pp_recalc=%d",
         lvl, cars_changed, statuses_changed, pp_recalc);
    if (cars_changed > 0) {
        rm_refresh_current_physics(); /* restores profile caches + selected car PP */
        rm_request_car_select_refresh();
        rm_request_save();
    }
    rm_refresh_owned_and_selected();
    return 0;
}

/* ------------------------------------------------------------------ */
/* Instant Progress: award a win on the currently selected map event   */
/* and run the normal post-race progression/cutscene/dialog hooks.     */
/* ------------------------------------------------------------------ */
/* ProgressionMapPinsDatabase.Populate clears CareerModeMapEventSelect's
 * HighlightedPin and then lets CreateEventPin highlight the first pin it
 * creates (the Regulation pin). That is fine on a fresh map entry, but after
 * Instant Progress on a non-Regulation pin (crew/ladder/restriction/etc.) it
 * makes AutoSelectGroupOrEvent select the Regulation pin instead of keeping
 * the pin the player was progressing. Capture the completed event's pin
 * identity and re-highlight its replacement after the pin rebuild. */
static void *instant_pin_component(void *item, void *event_pin_class) {
    if (!item || !event_pin_class) return NULL;
    typedef void *(*GetComponentFn)(void *, void *);
    return ((GetComponentFn)il2_fn(0xae3c80u))(item, event_pin_class);
}

static void *instant_find_pin_for_event(void *event_select, void *old_event) {
    if (!event_select || !old_event) return NULL;
    void *event_pin_class = il2_class_from_cell(0x1889628u);
    if (!event_pin_class) event_pin_class = il2_class_from_cell(0x1874e10u);
    if (!event_pin_class) return NULL;

    char *old_ev = (char *)old_event;
    void *old_parent = *(void **)(old_ev + 0xa0);
    void *old_group = *(void **)(old_ev + 0x98);
    /* current EventPins / GroupPins / CustomPins / HubEventPins lists */
    static const uint32_t list_offsets[] = { 0x28u, 0x30u, 0x40u, 0x48u };
    void *parent_match = NULL;

    for (size_t li = 0; li < sizeof(list_offsets) / sizeof(list_offsets[0]); li++) {
        void *list = *(void **)((char *)event_select + list_offsets[li]);
        if (!list) continue;
        int n = il2_list_size(list);
        void **items = il2_list_items(list);
        if (!items) continue;
        for (int i = 0; i < n; i++) {
            void *item = items[i];
            if (!item) continue;
            void *pin = instant_pin_component(item, event_pin_class);
            if (!pin) continue;
            char *p = (char *)pin;
            uint8_t is_event_pin = *(uint8_t *)(p + 0x60);
            uint8_t is_group_pin = *(uint8_t *)(p + 0x61);
            if (is_event_pin) {
                void *ev = *(void **)(p + 0x68);
                if (!ev) continue;
                if (ev == old_event) return pin;
                char *e = (char *)ev;
                void *parent = *(void **)(e + 0xa0);
                void *group = *(void **)(e + 0x98);
                if (old_parent && parent == old_parent) {
                    if (group && old_group && group == old_group) return pin;
                    if (!parent_match) parent_match = pin;
                }
            } else if (is_group_pin) {
                void *group = *(void **)(p + 0x70);
                if (group && old_group && group == old_group) return pin;
            }
        }
    }
    return parent_match;
}

static void instant_restore_pin_selection(void *map, void *event_select,
                                          void *old_event) {
    if (!map || !event_select || !old_event) return;
    void *pin = instant_find_pin_for_event(event_select, old_event);
    LOGI("instant progress: restore pin event=%p parent=%p group=%p -> pin=%p",
         old_event, *(void **)((char *)old_event + 0xa0),
         *(void **)((char *)old_event + 0x98), pin);
    if (!pin) return;
    *(void **)((char *)event_select + 0xf8) = pin;
    ((void (*)(void *, uint64_t))il2_fn(0x731ff0u))(map, 0);
    void *pane = *(void **)((char *)map + 0x90);
    void *selected = pane ? *(void **)((char *)pane + 0x1f0) : NULL;
    int sel_id = selected ? *(int *)((char *)selected + 0x84) : -1;
    LOGI("instant progress: pin restored, selected event=%p id=%d",
         selected, sel_id);
}

static int instant_progress_action(void) {
    /* Metadata usage cells for classes referenced only by later-game code are
     * lazily filled by il2cpp_codegen_initialize_method. Before the first race
     * the RaceResultsData / GameStateFacade class cells can still be NULL, so
     * initialize the usage sets for the game's own OnAutoCompletePress and
     * RaceRewardScreen.OnActivate methods before touching them. */
    typedef void (*InitMethodFn)(uint32_t);
    InitMethodFn init_method = (InitMethodFn)il2_fn(0x11951ecu);
    init_method(4302u);   /* CareerModeMapScreen.OnAutoCompletePress usages */
    init_method(16873u);  /* RaceRewardScreen.OnActivate usages */
    LOGI("instant progress: usage cells rrd=%p gs=%p rei=%p",
         il2_class_from_cell(0x186cd60u), il2_class_from_cell(0x186c478u),
         il2_class_from_cell(0x1895f80u));

    /* Prefer the live ScreenManager state; this also recovers when native
     * hooks were installed after the map was already opened/selected. */
    void *map = NULL;
    void *event = NULL;
    void *csm = ((void *(*)(void *, uint64_t))il2_fn(0x5b53a8u))(NULL, 0);
    int active_id = -1;
    void *active_screen = NULL;
    if (csm) {
        active_screen = *(void **)((char *)csm + 0x30);
        active_id = ((int (*)(void *, uint64_t))il2_fn(0x70dae4u))(csm, 0);
        if (active_id == 2 && active_screen) {
            map = active_screen;
            if (instant_replace_gchandle(&g_instant_map_screen_handle,
                                         map, "map screen") != 0)
                __atomic_store_n(&g_instant_map_active, 0, __ATOMIC_RELEASE);
            else
                __atomic_store_n(&g_instant_map_active, 1, __ATOMIC_RELEASE);
        }
    }
    if (!map && __atomic_load_n(&g_instant_map_active, __ATOMIC_ACQUIRE)) {
        map = instant_gchandle_target(&g_instant_map_screen_handle);
        if (!map) {
            __atomic_store_n(&g_instant_map_active, 0, __ATOMIC_RELEASE);
            instant_clear_gchandle(&g_instant_map_screen_handle);
            instant_clear_gchandle(&g_instant_selected_event_handle);
        }
    }
    if (map) {
        void *pane = *(void **)((char *)map + 0x90);
        if (pane)
            event = *(void **)((char *)pane + 0x1f0);
    }
    if (!event)
        event = instant_gchandle_target(&g_instant_selected_event_handle);
    LOGI("instant progress: csm=%p active_id=%d active=%p map=%p event=%p "
         "tracked_active=%d map_h=%u event_h=%u",
         csm, active_id, active_screen, map, event,
         __atomic_load_n(&g_instant_map_active, __ATOMIC_ACQUIRE),
         (unsigned)__atomic_load_n(&g_instant_map_screen_handle, __ATOMIC_ACQUIRE),
         (unsigned)__atomic_load_n(&g_instant_selected_event_handle, __ATOMIC_ACQUIRE));
    int map_ok = (active_id == 2) ||
                 __atomic_load_n(&g_instant_map_active, __ATOMIC_ACQUIRE);
    if (!map || !map_ok) {
        __atomic_store_n(&g_instant_map_active, 0, __ATOMIC_RELEASE);
        instant_clear_gchandle(&g_instant_map_screen_handle);
        instant_clear_gchandle(&g_instant_selected_event_handle);
        return RM_RC_ACTION_BLOCKED;
    }
    if (!event) return RM_RC_ACTION_INVALID;

    void *profile = rm_get_profile();
    if (!profile) return RM_RC_ACTION_NO_PROFILE;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return RM_RC_ACTION_NO_PROFILE;

    /* Ensure RaceEventInfo.Instance exists and bind the selected event the
     * same way the normal OnConfirmedEventStart/race-start path does. */
    ((void (*)(void *, uint64_t))il2_fn(0x8a4e08u))(NULL, 0);
    void *rei_cls = il2_class_from_cell(0x1895f80u);
    if (!rei_cls) { LOGE("instant progress: RaceEventInfo class null"); return RM_RC_ACTION_NO_TARGET; }
    void *rei_statics = *(void **)((char *)rei_cls + 0xa0);
    if (!rei_statics) { LOGE("instant progress: RaceEventInfo statics null"); return RM_RC_ACTION_NO_TARGET; }
    void *rei = *(void **)rei_statics;
    if (!rei) { LOGE("instant progress: RaceEventInfo instance null"); return RM_RC_ACTION_NO_TARGET; }
    ((void (*)(void *, void *))il2_fn(0x8a5cecu))(rei, event);

    /* Build synthetic win/loss RaceResultsData like the game's own
     * CareerModeMapScreen.OnAutoCompletePress does. */
    void *you = il2_new_object(0x186cd60u);
    void *them = il2_new_object(0x186cd60u);
    if (!you || !them) {
        LOGE("instant progress: RaceResultsData alloc failed you=%p them=%p", you, them);
        return RM_RC_ACTION_NO_TARGET;
    }

    char *ev = (char *)event;
    int event_id = *(int *)(ev + 0x84);
    *(uint8_t *)((char *)you + 0x10) = 1;      /* IsWinner */
    *(float *)((char *)you + 0x14) = 10.0f;    /* RaceTime */
    *(float *)((char *)you + 0x1c) = 200.0f;   /* TopRaceSpeedMPH */
    *(int *)((char *)you + 0x5c) = event_id;   /* EventID */
    *(uint8_t *)((char *)them + 0x10) = 0;     /* IsWinner = false */
    *(float *)((char *)them + 0x14) = 15.0f;   /* RaceTime */
    *(int *)((char *)them + 0x5c) = event_id;  /* EventID */

    /* Publish results to RaceResultsTracker (used by post-race flows). */
    ((void (*)(void *, void *))il2_fn(0x8b9e40u))(NULL, you);  /* set_You */
    ((void (*)(void *, void *))il2_fn(0x8b98d4u))(NULL, them); /* set_Them */

    /* Relay events: PlayerProfile.RaceCompleted appends a single partial leg
     * to RelayManager via SetRaceResult. Instant Progress skips the relay race
     * sequence entirely, so map activation later calls
     * RelayManager.GoToNextRelayRaceIfRequired and can open RelayResultsScreen
     * with mismatched state: for grind relays SetupGrindRelay never ran, so
     * GetRaceCount() is 0 while GetRacesDone() is 1 and SetupResultPrefabs
     * builds no entries; InitRaceCompletedAnim then throws
     * ArgumentOutOfRangeException and the relay screen becomes unresponsive.
     * Clear RelayManager before and after RaceCompleted so no partial relay
     * results screen opens and progression returns straight to the map. */
    int is_relay = (*(uint8_t *)(ev + 0x5d) & 1);
    if (is_relay) {
        ((void (*)(uint64_t))il2_fn(0x876284u))(0);
        LOGI("instant progress: relay event, RelayManager reset before RaceCompleted");
    }

    /* Normal profile win processing: stats, AddEventCompleted, daily battle
     * flags, mechanic counter, etc. */
    ((void (*)(void *, void *, void *, uint64_t))il2_fn(0x6168ecu))(profile, you, them, 0);
    LOGI("instant progress: RaceCompleted done");

    if (is_relay) {
        ((void (*)(uint64_t))il2_fn(0x876284u))(0);
        LOGI("instant progress: RelayManager reset after RaceCompleted");
    }

    /* World Tour / scheduled-pin events: mark the selected pin as raced/won
     * so the theme/sequence advances (also queues deferred narrative scenes). */
    void *txmgr = ((void *(*)(void *, uint64_t))il2_fn(0x6636e0u))(NULL, 0);
    void *pin_detail = *(void **)(ev + 0xa8);
    void *sched_pin = pin_detail ? *(void **)((char *)pin_detail + 0xa8) : NULL;
    int is_wt = ((int (*)(void *, uint64_t))il2_fn(0x8a126cu))(event, 0) & 1;
    LOGI("instant progress: event_id=%d is_wt=%d pin_detail=%p sched_pin=%p tx=%p",
         event_id, is_wt, pin_detail, sched_pin, txmgr);
    if (sched_pin && txmgr) {
        void *gs = il2_new_object(0x186c478u);
        if (gs) {
            ((void (*)(void *, uint64_t))il2_fn(0x7ebca4u))(gs, 0);
            void *theme = ((void *(*)(void *, uint64_t))il2_fn(0x669a98u))(txmgr, 0);
            if (!theme || il2_str_len(theme) <= 0)
                theme = ((void *(*)(void *, uint64_t))il2_fn(0x7ebd90u))(gs, 0);
            if (theme && il2_str_len(theme) > 0) {
                ((void (*)(void *, void *, void *, uint64_t, uint64_t))il2_fn(0x7ec488u))
                    (gs, theme, sched_pin, 1, 0);
                LOGI("instant progress: SetPinToRaced called");
            } else {
                LOGE("instant progress: no theme id for scheduled pin");
            }
        }
    }

    /* Award the event's base cash/gold/XP reward and, for Daily Battle,
     * apply/log its streak reward via the game's DailyBattleRewardManager. */
    void *reward = *(void **)(ev + 0x18);
    LOGI("instant progress: reward=%p", reward);
    if (reward) {
        int cash = ((int (*)(void *, uint64_t))il2_fn(0x8adf74u))(reward, 0);
        int gold = *(int *)((char *)reward + 0x10);
        /* XPPrize (+0x20) defaults to -1 and is only an optional override;
         * the game normally computes race XP through XPEventsDatabase. */
        int xp = *(int *)((char *)reward + 0x20);
        void *gd = ((void *(*)(void *, uint64_t))il2_fn(0x7e9e94u))(NULL, 0);
        void *xpdb = gd ? ((void *(*)(void *, uint64_t))il2_fn(0x7e9ddcu))(gd, 0) : NULL;
        if (xpdb && *(void **)((char *)xpdb + 0x28)) {
            int calc_xp = ((int (*)(void *, uint64_t, uint64_t))il2_fn(0x91be7cu))(xpdb, 1, 0);
            if (calc_xp > 0) xp = calc_xp;
        }
        int is_daily = ((int (*)(void *, uint64_t))il2_fn(0x8a0dc0u))(event, 0) & 1;
        if (is_daily) {
            void *dbm = ((void *(*)(void *, uint64_t))il2_fn(0x5b9944u))(NULL, 0);
            void *req = ((void *(*)(void *, uint64_t))il2_fn(0x8a6600u))(NULL, 0);
            if (dbm && req) {
                int consecutive = *(int *)((char *)pd + 0x128);
                int tier = ((int (*)(void *, uint64_t))il2_fn(0x8a6650u))(req, 0);
                void *dr = ((void *(*)(void *, int, int, int, uint64_t))il2_fn(0x5c1dc0u))
                    (dbm, consecutive, tier, 1, 0);
                if (dr) {
                    ((void (*)(void *, void *, uint64_t))il2_fn(0x5c2424u))(dr, profile, 0);
                    /* ApplyToProfile advances the streak count; log the new value. */
                    int consecutive_after = *(int *)((char *)pd + 0x128);
                    ((void (*)(void *, int, int, uint64_t))il2_fn(0x621560u))
                        (profile, consecutive_after, 1, 0);
                    int val = ((int (*)(void *, uint64_t))il2_fn(0x5c23acu))(dr, 0);
                    int type = ((int (*)(void *, uint64_t))il2_fn(0x5c23c4u))(dr, 0);
                    if (type == 1) gold -= val; else cash -= val;
                }
            }
        }
        if (cash < 0) cash = 0;
        if (gold < 0) gold = 0;
        if (xp < 0) xp = 0;
        if (cash || gold || xp) {
            ((void (*)(void *, int, int, int, uint64_t))il2_fn(0x6166f4u))
                (profile, cash, gold, xp, 0);
        }
        LOGI("instant progress: rewards cash=%d gold=%d xp=%d daily=%d xpdb=%p",
             cash, gold, xp, is_daily, xpdb);
    }

    /* High-stakes / boss event bookkeeping (boss car, boost status, etc.). */
    int high = ((int (*)(void *, uint64_t))il2_fn(0x8a13b4u))(event, 0) & 1;
    if (high) {
        ((void (*)(void *, int, void *, uint64_t))il2_fn(0x674278u))(NULL, 1, event, 0);
        LOGI("instant progress: DoRaceReward called");
    }

    /* Refresh map / World Tour theme progression to the next event. */
    if (map) {
        int map_pane = ((int (*)(void))il2_fn(0x72e0b0u))();
        void *event_select = *(void **)((char *)map + 0x80);
        LOGI("instant progress: refresh map=%p pane=%d event_select=%p is_wt=%d sched_pin=%p",
             map, map_pane, event_select, is_wt, sched_pin);
        if (map_pane == 5 && txmgr) {
            ((void (*)(void *, uint64_t))il2_fn(0x66a9f8u))(txmgr, 0);
            LOGI("instant progress: TierXManager.RefreshThemeMap called");
        } else if (event_select && map_pane >= 0 && map_pane != 5) {
            /* Rebuild career map pins and re-run the normal single-player
             * panel setup. Restriction/ladder pins are created with the
             * current event data by ProgressionMapPinsDatabase.Populate, so
             * they only update after the EventSelect is cleared and
             * repopulated like CareerModeMapScreen.OnActivate does. */
            ((void (*)(void *, uint64_t))il2_fn(0x68faf8u))(event_select, 0);
            ((void (*)(void *, uint64_t))il2_fn(0x7318dcu))(map, (uint32_t)map_pane);
            LOGI("instant progress: career map pins rebuilt (pane=%d)", map_pane);
            instant_restore_pin_selection(map, event_select, event);
        } else {
            ((void (*)(void *, uint64_t))il2_fn(0x731ff0u))(map, 0);
            LOGI("instant progress: AutoSelectGroupOrEvent called");
        }
    }

    /* Post-race cutscenes/dialogs (crew member/leader/boss defeats, narrative
     * scenes, high-stakes finished screen, deferred world tour scenes). */
    int cutscene = 0;
    typedef uint64_t (*SetupFn)(void *, uint64_t, uint64_t);
    int screen_after_refresh = active_id;
    void *csm2 = ((void *(*)(void *, uint64_t))il2_fn(0x5b53a8u))(NULL, 0);
    if (csm2)
        screen_after_refresh = ((int (*)(void *, uint64_t))il2_fn(0x70dae4u))(csm2, 0);
    LOGI("instant progress: screen after map refresh=%d", screen_after_refresh);
    if (screen_after_refresh == 2) {
        if (((SetupFn)il2_fn(0x8efd08u))(NULL, 0, 0) & 1u) cutscene = 1;
        LOGI("instant progress: crew cutscene=%d", cutscene);
        if (pin_detail) {
            if (((SetupFn)il2_fn(0x8eff80u))(NULL, 0, 0) & 1u) cutscene = 1;
            LOGI("instant progress: narrative cutscene=%d", cutscene);
        }
        if (!cutscene && sched_pin && pin_detail && txmgr) {
            ((void (*)(void *, uint64_t))il2_fn(0x737560u))(map, 0);
        }
    } else {
        cutscene = 1;
    }

    /* Show eligible progression popup dialogs only while the main map is the
     * active screen (never over a cutscene/crew progression screen). */
    int screen_final = screen_after_refresh;
    void *csm3 = ((void *(*)(void *, uint64_t))il2_fn(0x5b53a8u))(NULL, 0);
    if (csm3)
        screen_final = ((int (*)(void *, uint64_t))il2_fn(0x70dae4u))(csm3, 0);
    LOGI("instant progress: final screen=%d", screen_final);
    if (screen_final == 2) {
        void *gd2 = ((void *(*)(void *, uint64_t))il2_fn(0x7e9e94u))(NULL, 0);
        if (gd2) {
            void *pp = ((void *(*)(void *, uint64_t))il2_fn(0x7e9e34u))(gd2, 0);
            if (pp) {
                ((void (*)(void *, int, void *, uint64_t))il2_fn(0x6422dcu))(pp, 0x22, NULL, 0);
                ((void (*)(void *, int, void *, uint64_t))il2_fn(0x6422dcu))(pp, 2, NULL, 0);
            }
        }
    }

    rm_request_save();
    LOGI("instant progress: event=%d pin=%p cutscene=%d", event_id, sched_pin, cutscene);
    return 0;
}

static void exec_cmd(Cmd *c) {
    c->result = 0;
    c->rc = 0;
    switch (c->op) {
        case OP_REFRESH_CARS:
            c->rc = rm_refresh_cars_action();
            break;
        case OP_GIVE_CAR:
            c->rc = rm_give_car_action(c->a0);
            break;
        case OP_REVOKE_CAR:
            c->rc = rm_revoke_car_action(c->a0);
            break;
        case OP_GIVE_ALL_CARS:
            c->rc = rm_give_all_cars_action();
            break;
        case OP_REVOKE_ALL_CARS:
            c->rc = rm_revoke_all_cars_action();
            break;
        case OP_SET_UPGRADE_LEVEL:
            c->rc = rm_set_upgrade_level_action(c->a0, c->a1);
            break;
        case OP_GIVE_ALL_UPGRADES:
            c->rc = rm_apply_all_upgrades_action(5);
            break;
        case OP_REVOKE_ALL_UPGRADES:
            c->rc = rm_apply_all_upgrades_action(0);
            break;
        case OP_GIVE_ALL_CARS_UPGRADES:
            c->rc = rm_apply_all_cars_upgrades_action(5);
            break;
        case OP_REVOKE_ALL_CARS_UPGRADES:
            c->rc = rm_apply_all_cars_upgrades_action(0);
            break;
        case OP_INSTANT_PROGRESS:
            c->rc = instant_progress_action();
            break;
        case OP_APPLY_FLAG_PATCHES:
            apply_flag_patches();
            c->rc = 0;
            break;
        default:
            c->rc = RM_RC_ACTION_INVALID;
            break;
    }
}

static void drain_commands(void) {
    if (tl_in_drain) return;
    tl_in_drain = 1;
    int cv_ok = ensure_cmd_cv();
    for (;;) {
        Cmd *c = NULL;
        pthread_mutex_lock(&g_cmd_mu);
        for (int i = 0; i < CMD_SLOTS; i++) {
            if (g_cmds[i].state == 1) {
                c = &g_cmds[i];
                c->state = 2;
                break;
            }
        }
        if (!c) {
            __atomic_store_n(&g_has_pending, 0, __ATOMIC_RELEASE);
            pthread_mutex_unlock(&g_cmd_mu);
            break;
        }
        pthread_mutex_unlock(&g_cmd_mu);
        exec_cmd(c);
        pthread_mutex_lock(&g_cmd_mu);
        if (c->state == 2) c->state = 3;
        else if (c->state == 4) c->state = 0;
        if (cv_ok)
            pthread_cond_broadcast(&g_cmd_cv);
        pthread_mutex_unlock(&g_cmd_mu);
    }
    tl_in_drain = 0;
}

/* Execute a resource command on the Unity main thread and wait for result.
 * Returns an action result (0/-1/-2/-3/-4) when executed, or a dedicated
 * dispatcher code (-10..-15) for infrastructure failures/timeouts. Timeout
 * codes are intentionally distinct from action codes so nativeInstantProgress
 * can tell "not on map/cutscene" (-4) from "timed out" (-13/-14). */
static int rm_dispatch_sync(int op, int a0, int a1, int *out_result) {
    if (!__atomic_load_n(&g_dispatch_ready, __ATOMIC_ACQUIRE))
        return RM_RC_DISPATCH_NOT_READY;
    if (!ensure_cmd_cv()) {
        LOGE("rm_dispatch_sync: command condvar unavailable");
        return RM_RC_DISPATCH_INIT_FAILED;
    }
    int mytid = current_tid();
    if (tl_is_unity ||
        (g_unity_tid && mytid == __atomic_load_n(&g_unity_tid, __ATOMIC_ACQUIRE))) {
        Cmd tmp;
        memset(&tmp, 0, sizeof(tmp));
        tmp.state = 2;
        tmp.op = op;
        tmp.a0 = a0;
        tmp.a1 = a1;
        exec_cmd(&tmp);
        if (out_result) *out_result = tmp.result;
        return tmp.rc;
    }
    pthread_mutex_lock(&g_cmd_mu);
    Cmd *c = NULL;
    for (int i = 0; i < CMD_SLOTS; i++) {
        if (g_cmds[i].state == 0) {
            c = &g_cmds[i];
            break;
        }
    }
    if (!c) {
        pthread_mutex_unlock(&g_cmd_mu);
        return RM_RC_DISPATCH_NO_SLOTS;
    }
    memset(c, 0, sizeof(*c));
    c->state = 1;
    c->op = op;
    c->a0 = a0;
    c->a1 = a1;
    __atomic_store_n(&g_has_pending, 1, __ATOMIC_RELEASE);

    /* g_cmd_cv is initialized with CLOCK_MONOTONIC, so the deadline must use
     * the same clock (immune to wall-clock jumps). */
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        LOGE("rm_dispatch_sync: clock_gettime(CLOCK_MONOTONIC) failed errno=%d", errno);
        c->state = 0;
        pthread_mutex_unlock(&g_cmd_mu);
        return RM_RC_DISPATCH_CLOCK_FAILED;
    }
    ts.tv_sec += (op == OP_INSTANT_PROGRESS) ? 15 : 3;
    int rc = RM_RC_OK;
    while (c->state == 1 || c->state == 2) {
        int wr = pthread_cond_timedwait(&g_cmd_cv, &g_cmd_mu, &ts);
        if (wr == ETIMEDOUT) {
            if (c->state == 1) {
                c->state = 0;
                rc = RM_RC_DISPATCH_TIMEOUT_QUEUED;
            } else if (c->state == 2) {
                c->state = 4; /* abandoned; hook will free it after exec */
                rc = RM_RC_DISPATCH_TIMEOUT_RUNNING;
            }
            break;
        }
    }
    if (rc == RM_RC_OK) {
        rc = c->rc;
        if (out_result) *out_result = c->result;
        if (c->state == 3) c->state = 0;
    }
    pthread_mutex_unlock(&g_cmd_mu);
    return rc;
}

/* ------------------------------------------------------------------ */
/* Hooks                                                               */
/* ------------------------------------------------------------------ */
static ModHook h_spend_fuel, h_get_fuel;
static ModHook h_get_account, h_get_boost_used;
static ModHook h_calc_rating, h_engine_update, h_main_countdown;
static ModHook h_headstart_countdown, h_handle_inputs, h_show_finish_text;
static ModHook h_car_select_update, h_screen_manager_late_update;
static ModHook h_event_panel_selected, h_map_activate, h_map_deactivate, h_map_event_selected;

/* --- Fuel ---------------------------------------------------------- */
static int (*volatile orig_spend_fuel)(void *, int);

static int hook_spend_fuel(void *self, int amount) {
    if (flag_on(FLAG_INFINITE_FUEL) && self &&
        *(void **)((char *)self + 0x18)) {
        return 1;
    }
    int (*orig)(void *, int) = __atomic_load_n(&orig_spend_fuel, __ATOMIC_ACQUIRE);
    if (!orig) return 0;
    return orig(self, amount);
}

/* FuelManager.CurrentMaxFuel (0x8286fc) dereferences the IAP/currency
 * configuration without null checks. During startup GetFuel is called before
 * those configurations are loaded, so calling it from the hook raised a
 * managed NullReferenceException in IAPDatabase.UpgradedGasTankSize and could
 * abort CSRInitialisation. Replicate the same calculation only when the
 * required config pointers are present, otherwise fall back to vanilla. */
static int fuel_max_fuel_safe(void *profile) {
    if (!profile) return -1;
    void *pd = *(void **)((char *)profile + 0x18);
    if (!pd) return -1;
    void *gd = ((void *(*)(void *))il2_fn(0x7e9e94u))(NULL);
    if (!gd) return -1;
    if (*(uint8_t *)((char *)pd + 0x548)) { /* HasUpgradedFuelTank */
        void *iap = *(void **)((char *)gd + 0x88); /* GameDatabase.IAPs */
        if (!iap) return -1;
        void *cfg = *(void **)((char *)iap + 0x28); /* IAPDatabase.Configuration */
        if (!cfg) return -1;
        int max = *(int *)((char *)cfg + 0x4c); /* UpgradedGasTankSize */
        return max > 0 ? max : -1;
    }
    void *cdb = *(void **)((char *)gd + 0x40); /* GameDatabase.Currencies */
    if (!cdb) return -1;
    void *cur = *(void **)((char *)cdb + 0x28); /* CurrenciesConfiguration */
    if (!cur) return -1;
    void *fuel = *(void **)((char *)cur + 0x18); /* Fuel config */
    if (!fuel) return -1;
    int max = *(int *)((char *)fuel + 0x1c);
    return max > 0 ? max : -1;
}

static int (*volatile orig_get_fuel)(void *);

static int hook_get_fuel(void *self) {
    int (*orig)(void *) = __atomic_load_n(&orig_get_fuel, __ATOMIC_ACQUIRE);
    if (!orig) return 0;
    int r = orig(self);
    if (flag_on(FLAG_INFINITE_FUEL) && self) {
        int max = fuel_max_fuel_safe(self);
        if (max > 0) return max;
    }
    return r;
}

/* --- Super nitrous (count + used hooks; eligibility via g_dyn) ------ */
static void *(*volatile orig_get_account)(void *);

static void *hook_get_account(void *self) {
    void *(*orig)(void *) = __atomic_load_n(&orig_get_account, __ATOMIC_ACQUIRE);
    if (!orig) return NULL;
    void *acct = orig(self);
    if (acct) {
        /* Account +0x64 = SuperNitrous. Do NOT touch +0x5c Gold/+0x60 Cash.
         * nitro_touch_account() applies/restores the override and keeps the
         * value from sticking in the persisted account after toggle off. */
        nitro_touch_account(acct);
    }
    return acct;
}

static int (*volatile orig_get_boost_used)(void *);

static int hook_get_boost_used(void *self) {
    if (flag_on(FLAG_SUPER_NITROUS)) return 0;
    int (*orig)(void *) = __atomic_load_n(&orig_get_boost_used, __ATOMIC_ACQUIRE);
    if (!orig) return 0;
    return orig(self);
}

/* --- Auto perfect shift -------------------------------------------- */
static uintptr_t get_local_competitor(uintptr_t base) {
    uintptr_t slot = *(uintptr_t *)(base + 0x18af978u);
    if (slot < 0x10000u) return 0;
    uintptr_t klass = *(uintptr_t *)slot;
    if (klass < 0x10000u || (klass & 7u)) return 0;
    uintptr_t statics = *(uintptr_t *)(klass + 0xa0u);
    if (statics < 0x10000u || (statics & 7u)) return 0;
    uintptr_t mgr = *(uintptr_t *)statics;
    if (mgr < 0x10000u || (mgr & 7u)) return 0;
    typedef uintptr_t (*GetLocalFn)(uintptr_t, uint64_t);
    uintptr_t local = ((GetLocalFn)(base + 0x848b88u))(mgr, 0);
    if (local < 0x10000u || (local & 7u)) return 0;
    return local;
}

static uintptr_t get_local_human_car(uintptr_t base) {
    uintptr_t local = get_local_competitor(base);
    if (!local) return 0;
    uintptr_t car = *(uintptr_t *)(local + 0x10u);
    if (car < 0x10000u || (car & 7u)) return 0;
    return car;
}

/* LocalCompetitor.CanStartEvent (0x7617a0): the game's own gate for when
 * the human may launch. For normal events it returns true immediately; for
 * Relay/AutoHeadstart events it waits until the opponent's headstart delay
 * has elapsed after RaceStarted. Fail open if the competitor is unavailable
 * so a missing object can never deadlock the launch. */
static int local_competitor_can_start(void) {
    uintptr_t local = get_local_competitor(g_base);
    if (local < 0x10000u || (local & 7u)) return 1;
    typedef uint8_t (*CanStartFn)(void *, uint64_t);
    return ((CanStartFn)il2_fn(0x7617a0u))((void *)local, 0) & 1u;
}

static void (*volatile orig_calc_rating)(void *);

static void hook_calc_rating(void *gcl) {
    void (*orig)(void *) = __atomic_load_n(&orig_calc_rating, __ATOMIC_ACQUIRE);
    if (!orig) return;
    orig(gcl);
    if (!flag_on(FLAG_AUTO_SHIFT) || !gcl) return;

    char *g = (char *)gcl;
    if (*(int32_t *)(g + 0x28) != 8) return; /* GearChangeRating.Perfect */
    if (*(int32_t *)(g + 0x2c) != 3) return; /* RPMRegion.Now */
    float n = *(float *)(g + 0x4c);
    float pstart = *(float *)(g + 0x5c);
    float pend = *(float *)(g + 0x60);
    if (!(n >= pstart && n <= pend)) return;

    void *car = *(void **)(g + 0xa0);
    if (!car) return;

    uintptr_t human = get_local_human_car(g_base);
    if (human && human != (uintptr_t)car) return;

    void *gearbox = *(void **)((char *)car + 0x40);
    if (!gearbox) return;
    int cur_gear = *(int32_t *)((char *)gearbox + 0x28);
    if (cur_gear < 1) return;
    float clutch = *(float *)((char *)gearbox + 0x38);
    if (clutch < 1.0f) return;

    typedef uint64_t (*GearShiftUpFn)(void *, uint64_t);
    if (!(((GearShiftUpFn)(g_base + 0x7f4118u))(gearbox, 0) & 1u)) return;

    void *engine = *(void **)((char *)car + 0x38);
    if (engine) {
        typedef void (*SetBustingFn)(void *, uint64_t, uint64_t);
        ((SetBustingFn)(g_base + 0x5d3c9cu))(engine, 0, 0);
    }

    int new_gear = *(int32_t *)((char *)gearbox + 0x28);
    typedef void (*GearUpFn)(void *, uint64_t, uint64_t);
    ((GearUpFn)(g_base + 0x7f6a68u))(gcl, (uint64_t)(new_gear == 1), 0);
}

/* --- Auto perfect start (part of the Auto Perfect Shift flag) -------
 * The race countdown freezes after "1" has finished displaying and only
 * proceeds to GO once the human car's rev needle is inside the perfect
 * launch band computed by GearChangeLogic.CalculateForLaunch:
 *   GCL+0x4c normalised RPM
 *   GCL+0x5c perfect launch band start
 *   GCL+0x60 perfect launch band end
 * Returning -1 means state unknown / not in neutral: callers fail open so
 * the countdown can never deadlock when the car is unavailable. */
static int human_car_in_perfect_launch_band(void) {
    uintptr_t human = get_local_human_car(g_base);
    if (human < 0x10000u || (human & 7u)) return -1;
    char *car = (char *)human;
    void *gearbox = *(void **)(car + 0x40);
    void *gcl = *(void **)(car + 0x50);
    if (!gearbox || !gcl) return -1;
    if (*(int32_t *)((char *)gearbox + 0x28) != 0) return -1;
    float n = *(float *)((char *)gcl + 0x4c);
    float pstart = *(float *)((char *)gcl + 0x5c);
    float pend = *(float *)((char *)gcl + 0x60);
    if (!(pend > pstart)) return -1;
    return (n >= pstart && n <= pend) ? 1 : 0;
}

static float game_delta_time(void) {
    typedef float (*DeltaTimeFn)(uint64_t, uint64_t);
    return ((DeltaTimeFn)il2_fn(0x112906cu))(0, 0);
}

/* MainRaceCountdown.Update (0x770bf0) and HeadstartRaceCountdown.Update
 * (0x5d8df4): state (+0x14) == 2 and count (+0x1c) == 0 is the transition
 * after "1" was shown and before GO. Hold the timer just below the
 * per-number display duration (RaceCentreMessaging+0x6c) while the rev
 * needle is outside the perfect launch band.
 *
 * AutoHeadstart / Relay events (negative time difference) use a separate
 * HeadstartRaceCountdown for the visible 3-2-1-GO while MainRaceCountdown
 * runs hidden and fires the actual RaceStarted event earlier so the AI can
 * launch with its headstart. The human is then gated by
 * LocalCompetitor.CanStartEvent until the headstart delay has elapsed (the
 * same moment the visible GO fires). In that mode MainRaceCountdown must run
 * untouched, and only the visible HeadstartRaceCountdown GO is held until
 * both the headstart delay is over and the needle is in the perfect band. */
static void (*volatile orig_main_countdown_update)(void *);
static void (*volatile orig_headstart_countdown_update)(void *);
static int g_countdown_holding = 0;
static void *g_countdown_holding_self = NULL;
/* Set when GO is allowed with the needle already inside the perfect launch
 * band. Engine.OrderedUpdate consumes it to perform the perfect launch even
 * if the needle moves out of the narrow band before its next physics update. */
static volatile int g_pending_perfect_launch = 0;
/* True for the duration of an AutoHeadstart/Relay event countdown. In those
 * events RaceStateRace has already started (AI headstart) while the human's
 * visible GO is delayed. The game auto-upshifts neutral->1 via the
 * GearChangeUp driver input as soon as CanStartEvent opens; suppress only
 * that automatic launch while the flag is on so the held countdown can wait
 * for the perfect band and Engine.OrderedUpdate can perform the launch. */
static volatile int g_headstart_event_active = 0;

static void countdown_set_text_enabled(void *rcm, int enabled) {
    if (!rcm) return;
    typedef void (*SetEnabledFn)(void *, uint64_t, uint64_t);
    ((SetEnabledFn)il2_fn(0x89cb1cu))(rcm, (uint64_t)(enabled ? 1 : 0), 0);
}

static int main_countdown_is_headstart(void *self) {
    if (!self) return 0;
    char *md = (char *)self;
    /* showCountdownGraphics (+0x31) is cleared in StartCountdown when the
     * event uses a negative Relay/AutoHeadstart time difference. */
    if (!*(uint8_t *)(md + 0x31)) return 1;
    void *rcm = *(void **)(md + 0x20);
    if (rcm) {
        void *hs = *(void **)((char *)rcm + 0x20);
        if (hs && *(float *)((char *)hs + 0x30) < 0.0f) return 1;
    }
    return 0;
}

static void log_perfect_probe(const char *why, void *md, void *rcm,
                              int band, int can_start) {
    uintptr_t human = get_local_human_car(g_base);
    int gear = -999;
    float rpm = 0.0f, pstart = 0.0f, pend = 0.0f;
    if (human >= 0x10000u && !(human & 7u)) {
        void *gb = *(void **)((char *)human + 0x40);
        void *gcl = *(void **)((char *)human + 0x50);
        if (gb) gear = *(int32_t *)((char *)gb + 0x28);
        if (gcl) {
            rpm = *(float *)((char *)gcl + 0x4c);
            pstart = *(float *)((char *)gcl + 0x5c);
            pend = *(float *)((char *)gcl + 0x60);
        }
    }
    float hsdiff = 0.0f;
    if (rcm) {
        void *hs = *(void **)((char *)rcm + 0x20);
        if (hs) hsdiff = *(float *)((char *)hs + 0x30);
    }
    int state = md ? *(int32_t *)((char *)md + 0x14) : -1;
    int count = md ? *(int32_t *)((char *)md + 0x1c) : -1;
    float timer = md ? *(float *)((char *)md + 0x10) : 0.0f;
    float dur = rcm ? *(float *)((char *)rcm + 0x6c) : 0.0f;
    LOGI("%s: band=%d can=%d gear=%d rpm=%.3f win=[%.3f,%.3f] state=%d count=%d timer=%.4f dur=%.4f hsdiff=%.3f",
         why, band, can_start, gear, rpm, pstart, pend, state, count,
         timer, dur, hsdiff);
}

/* Returns 1 when the countdown transition should be frozen this frame. */
static int countdown_should_hold_perfect_start(void *self, void *rcm,
                                               int require_can_start,
                                               int *out_band,
                                               int *out_can_start) {
    int band = -1;
    int can_start = 1;
    if (out_band) *out_band = -1;
    if (out_can_start) *out_can_start = 1;
    if (!self || !rcm) return 0;
    char *md = (char *)self;
    int state = *(int32_t *)(md + 0x14);
    int count = *(int32_t *)(md + 0x1c);
    if (state != 2 || count != 0) return 0;
    float duration = *(float *)((char *)rcm + 0x6c);
    float dt = game_delta_time();
    if (dt < 0.0f) dt = 0.0f;
    float timer = *(float *)(md + 0x10);
    if (!(duration > 0.0f && timer + dt > duration)) return 0;
    band = human_car_in_perfect_launch_band();
    if (require_can_start) can_start = local_competitor_can_start();
    if (out_band) *out_band = band;
    if (out_can_start) *out_can_start = can_start;
    int blocked = (band == 0);
    if (require_can_start && !can_start) blocked = 1;
    if (!blocked) {
        if (band == 1)
            __atomic_store_n(&g_pending_perfect_launch, 1, __ATOMIC_RELEASE);
        return 0;
    }
    __atomic_store_n(&g_pending_perfect_launch, 0, __ATOMIC_RELEASE);
    float hold = duration - dt - 0.0005f;
    if (hold < 0.0f) hold = 0.0f;
    *(float *)(md + 0x10) = hold;
    return 1;
}

static void countdown_apply_hold_state(void *self, void *rcm, int holding,
                                       int band, int can_start,
                                       const char *hold_log,
                                       const char *release_log) {
    if (holding) {
        if (g_countdown_holding && g_countdown_holding_self != self) {
            /* A new race/countdown took over; forget the stale owner. */
            g_countdown_holding = 0;
            g_countdown_holding_self = NULL;
        }
        if (!g_countdown_holding) {
            g_countdown_holding = 1;
            g_countdown_holding_self = self;
            log_perfect_probe(hold_log, self, rcm, band, can_start);
        }
        countdown_set_text_enabled(rcm, 0);
    } else if (g_countdown_holding && g_countdown_holding_self == self) {
        g_countdown_holding = 0;
        g_countdown_holding_self = NULL;
        countdown_set_text_enabled(rcm, 1);
        log_perfect_probe(release_log, self, rcm, band, can_start);
    }
}

static void hook_main_countdown_update(void *self) {
    void (*orig)(void *) =
        __atomic_load_n(&orig_main_countdown_update, __ATOMIC_ACQUIRE);
    void *rcm = self ? *(void **)((char *)self + 0x20) : NULL;
    int is_headstart = self ? main_countdown_is_headstart(self) : 0;
    if (self)
        __atomic_store_n(&g_headstart_event_active, is_headstart,
                         __ATOMIC_RELEASE);
    int holding = 0, band = -1, can_start = 1;
    if (flag_on(FLAG_AUTO_SHIFT) && self && !is_headstart)
        holding = countdown_should_hold_perfect_start(self, rcm, 0, &band,
                                                     &can_start);
    countdown_apply_hold_state(
        self, rcm, holding, band, can_start,
        "perfect start: countdown held until rev is in perfect band",
        "perfect start: rev in perfect band, proceeding to GO");
    if (orig) orig(self);
}

static void hook_headstart_countdown_update(void *self) {
    void (*orig)(void *) =
        __atomic_load_n(&orig_headstart_countdown_update, __ATOMIC_ACQUIRE);
    void *rcm = self ? *(void **)((char *)self + 0x20) : NULL;
    int holding = 0, band = -1, can_start = 1;
    if (flag_on(FLAG_AUTO_SHIFT) && self)
        holding = countdown_should_hold_perfect_start(self, rcm, 1, &band,
                                                     &can_start);
    countdown_apply_hold_state(
        self, rcm, holding, band, can_start,
        "perfect start: headstart countdown held until rev is in perfect band",
        "perfect start: headstart GO, rev in perfect band");
    if (orig) orig(self);
}

/* Engine.OrderedUpdate (0x5d4344): when the race is live (CarPhysics+0xdc
 * ableToStart, set by the GO RaceStarted event) and the human car is still in
 * neutral with the needle in the perfect launch band, perform the same
 * neutral-to-first-gear launch sequence as a player upshift. Running before
 * the original engine update lets Engine.OrderedUpdate trigger the launch on
 * the same physics frame. */
static void (*volatile orig_engine_ordered_update)(void *);

static void hook_engine_ordered_update(void *engine) {
    void (*orig)(void *) =
        __atomic_load_n(&orig_engine_ordered_update, __ATOMIC_ACQUIRE);
    if (flag_on(FLAG_AUTO_SHIFT) && engine) {
        char *e = (char *)engine;
        char *car = *(char **)(e + 0x20);
        uintptr_t human = get_local_human_car(g_base);
        if (car && human >= 0x10000u && !(human & 7u) &&
            (uintptr_t)car == human && *(uint8_t *)(car + 0xdc)) {
            void *gearbox = *(void **)(car + 0x40);
            void *gcl = *(void **)(car + 0x50);
            if (gearbox) {
                int gear = *(int32_t *)((char *)gearbox + 0x28);
                if (gear != 0) {
                    /* A manual launch already happened this race. */
                    __atomic_store_n(&g_pending_perfect_launch, 0,
                                     __ATOMIC_RELEASE);
                } else if (gcl && local_competitor_can_start()) {
                    float n = *(float *)((char *)gcl + 0x4c);
                    float pstart = *(float *)((char *)gcl + 0x5c);
                    float pend = *(float *)((char *)gcl + 0x60);
                    int in_band = pend > pstart && n >= pstart && n <= pend;
                    int pending = __atomic_load_n(&g_pending_perfect_launch,
                                                  __ATOMIC_ACQUIRE);
                    if (in_band || pending) {
                        typedef uint64_t (*GearShiftUpFn)(void *, uint64_t);
                        if (((GearShiftUpFn)(g_base + 0x7f4118u))
                                (gearbox, 0) & 1u) {
                            __atomic_store_n(&g_pending_perfect_launch, 0,
                                             __ATOMIC_RELEASE);
                            /* HandleInputs normally starts the human
                             * SpeedMileStoneTimer right before the launch
                             * gear-up. The headstart launch is performed here
                             * with the automatic GearChangeUp input cleared,
                             * so start it explicitly (CarPhysics+0x114 ->
                             * SpeedMileStoneTimer.Begin 0x6ff6a8). Without
                             * this the quarter/half-mile time stays -1 and
                             * the result screen reports a bogus -1.000s win. */
                            void *timer = *(void **)(car + 0xf0);
                            if (timer && *(uint8_t *)(car + 0x114)) {
                                *(uint8_t *)(car + 0x114) = 0;
                                typedef void (*TimerBeginFn)(void *, uint64_t);
                                ((TimerBeginFn)il2_fn(0x6ff6a8u))(timer, 0);
                            }
                            /* Match CalculateLaunchGearRating's PerfectLaunch
                             * value (3) so GearUp records DidGreatLaunch. */
                            *(int32_t *)((char *)gcl + 0x28) = 3;
                            typedef void (*SetBustingFn)(void *, uint64_t, uint64_t);
                            ((SetBustingFn)(g_base + 0x5d3c9cu))(engine, 0, 0);
                            int new_gear = *(int32_t *)((char *)gearbox + 0x28);
                            typedef void (*GearUpFn)(void *, uint64_t, uint64_t);
                            ((GearUpFn)(g_base + 0x7f6a68u))
                                (gcl, (uint64_t)(new_gear == 1), 0);
                            LOGI("perfect start: auto-launch rpm=%.3f win=[%.3f,%.3f] pending=%d",
                                 n, pstart, pend, pending);
                        }
                    }
                }
            }
        }
    }
    if (orig) orig(engine);
}

/* RaceCentreMessaging.ShowFinishText (0x89cf70): shows the YOU WIN/LOSE
 * banner through ShowText, which sets the shared text-animation hold timer
 * to (0.5 - HeadstartRaceCountdown.timeDifference). In headstart events that
 * value is negative (e.g. -3.3s), so the hold becomes ~3.8s. That outlasts
 * the ~2s post-race pause, leaving the banner stuck on screen until
 * FinishRace's HideWinLoseText forcibly clears it at the results transition.
 * Temporarily zero timeDifference only while ShowFinishText calls ShowText so
 * the banner uses the normal 0.5s hold and fades out cleanly. */
static void (*volatile orig_show_finish_text)(void *, void *, uint32_t);

static void hook_show_finish_text(void *rcm, void *text, uint32_t win) {
    void (*orig)(void *, void *, uint32_t) =
        __atomic_load_n(&orig_show_finish_text, __ATOMIC_ACQUIRE);
    void *hs = rcm ? *(void **)((char *)rcm + 0x20) : NULL;
    float saved = 0.0f;
    int changed = 0;
    if (flag_on(FLAG_AUTO_SHIFT) && hs) {
        saved = *(float *)((char *)hs + 0x30);
        if (saved != 0.0f) {
            *(float *)((char *)hs + 0x30) = 0.0f;
            changed = 1;
        }
    }
    if (orig) orig(rcm, text, win);
    if (changed)
        *(float *)((char *)hs + 0x30) = saved;
}

/* CarPhysics.HandleInputs (0x748780): in headstart/relay events the game
 * automatically sets GearChangeUp while neutral as soon as CanStartEvent
 * opens, launching the car regardless of the held countdown. Clear that
 * neutral launch input while the flag controls the start; throttle remains
 * untouched so the player can rev into the perfect band. Gears >= 1 are not
 * touched. */
static void (*volatile orig_handle_inputs)(void *);

static void hook_handle_inputs(void *car) {
    if (flag_on(FLAG_AUTO_SHIFT) && car &&
        __atomic_load_n(&g_headstart_event_active, __ATOMIC_ACQUIRE)) {
        char *c = (char *)car;
        uintptr_t human = get_local_human_car(g_base);
        if (human >= 0x10000u && !(human & 7u) &&
            (uintptr_t)car == human && *(uint8_t *)(c + 0xdc)) {
            void *gearbox = *(void **)(c + 0x40);
            if (gearbox && *(int32_t *)((char *)gearbox + 0x28) == 0)
                *(uint8_t *)(c + 0x2c) = 0;
        }
    }
    void (*orig)(void *) =
        __atomic_load_n(&orig_handle_inputs, __ATOMIC_ACQUIRE);
    if (orig) orig(car);
}

/* --- Main map / selected event tracking ----------------------------
 * Hooks run on the Unity main thread. Store selected map/event objects via
 * strong GC handles so the fallback cannot dereference a collected/moved
 * object. Replacing a handle publishes the new one before freeing the old,
 * and map deactivation / missing active map clears both roots. */
static void (*volatile orig_event_pane_selected)(void *, void *);

static void hook_event_pane_selected(void *pane, void *event) {
    if (event)
        instant_replace_gchandle(&g_instant_selected_event_handle,
                                 event, "selected event");
    void (*orig)(void *, void *) = __atomic_load_n(&orig_event_pane_selected, __ATOMIC_ACQUIRE);
    if (orig) orig(pane, event);
}

static void (*volatile orig_map_activate)(void *, int);

static void hook_map_activate(void *self, int already_on_stack) {
    if (self) {
        if (instant_replace_gchandle(&g_instant_map_screen_handle,
                                     self, "map screen") == 0)
            __atomic_store_n(&g_instant_map_active, 1, __ATOMIC_RELEASE);
    }
    void (*orig)(void *, int) = __atomic_load_n(&orig_map_activate, __ATOMIC_ACQUIRE);
    if (orig) orig(self, already_on_stack);
}

static void (*volatile orig_map_deactivate)(void *);

static void hook_map_deactivate(void *self) {
    void *tracked = instant_gchandle_target(&g_instant_map_screen_handle);
    if (!tracked || self == tracked) {
        __atomic_store_n(&g_instant_map_active, 0, __ATOMIC_RELEASE);
        instant_clear_gchandle(&g_instant_map_screen_handle);
        instant_clear_gchandle(&g_instant_selected_event_handle);
    }
    void (*orig)(void *) = __atomic_load_n(&orig_map_deactivate, __ATOMIC_ACQUIRE);
    if (orig) orig(self);
}

static void (*volatile orig_map_event_selected)(void *, void *, int);

static void hook_map_event_selected(void *self, void *event, int is_auto_select) {
    if (self)
        instant_replace_gchandle(&g_instant_map_screen_handle,
                                 self, "map screen");
    if (event)
        instant_replace_gchandle(&g_instant_selected_event_handle,
                                 event, "selected event");
    __atomic_store_n(&g_instant_map_active, 1, __ATOMIC_RELEASE);
    void (*orig)(void *, void *, int) = __atomic_load_n(&orig_map_event_selected, __ATOMIC_ACQUIRE);
    if (orig) orig(self, event, is_auto_select);
}

/* --- Deferred My Cars list refresh -------------------------------- */
static void (*volatile orig_car_select_update)(void *);

static void hook_car_select_update(void *self) {
    void (*orig)(void *) = __atomic_load_n(&orig_car_select_update, __ATOMIC_ACQUIRE);
    if (orig) orig(self);
    if (self && __atomic_exchange_n(&g_refresh_car_select, 0, __ATOMIC_ACQ_REL))
        rm_rebuild_car_select_screen(self);
}

/* --- Unity main-thread per-frame drain ------------------------------
 * ScreenManager.LateUpdate (0x70f0ec) is the persistent per-frame boundary.
 * CSRScreenManager.Awake (0x5b7c20) registers the singleton and tail-calls
 * ScreenManager.Awake (0x70e0a4); CSRInitialisers.MakeUI (0x901f2c)
 * instantiates the UI root and CSRInitialisers.Persist (0x900ad4) reparents
 * it under CSRInitialisation.get_Instance (0x8fff18), which calls
 * Object.DontDestroyOnLoad (0x90002c). ScreenManager.LateUpdate is therefore
 * invoked by Unity every frame across menu/scene transitions and race, after
 * all Update work. Its first instruction (0xb9401808: ldr w8,[x0,#0x18]) is
 * non-PC-relative and safe for the 4-byte B hook. Draining here (after the
 * original method) avoids mutating scene state inside arbitrary game code
 * that merely reads Time.deltaTime mid-Update. */
static void (*volatile orig_screen_manager_late_update)(void *);

static void hook_screen_manager_late_update(void *self) {
    if (!tl_is_unity) {
        tl_is_unity = 1;
        __atomic_store_n(&g_unity_tid, current_tid(), __ATOMIC_RELEASE);
    }
    void (*orig)(void *) =
        __atomic_load_n(&orig_screen_manager_late_update, __ATOMIC_ACQUIRE);
    if (orig) orig(self);
    if (__atomic_load_n(&g_has_pending, __ATOMIC_ACQUIRE))
        drain_commands();
}

/* ------------------------------------------------------------------ */
/* Hook installation                                                   */
/* ------------------------------------------------------------------ */
typedef struct {
    ModHook *hook;
    uint32_t offset;
    void *replacement;
    void **orig_slot;
    const char *name;
} HookDef;

static void install_hooks(void) {
    HookDef defs[] = {
        { &h_spend_fuel,       0x616114u, (void *)hook_spend_fuel,       (void **)&orig_spend_fuel,       "SpendFuel" },
        { &h_get_fuel,         0x616224u, (void *)hook_get_fuel,         (void **)&orig_get_fuel,         "GetFuel" },
        { &h_get_account,      0x6abf78u, (void *)hook_get_account,      (void **)&orig_get_account,      "UserManager.get_currentAccount" },
        { &h_get_boost_used,   0x611230u, (void *)hook_get_boost_used,   (void **)&orig_get_boost_used,   "PlayerProfile.get_BoostNitrousUsed" },
        { &h_calc_rating,      0x7f6308u, (void *)hook_calc_rating,      (void **)&orig_calc_rating,      "GearChangeLogic.CalculateChangeGearRating" },
        { &h_engine_update,    0x5d4344u, (void *)hook_engine_ordered_update, (void **)&orig_engine_ordered_update, "Engine.OrderedUpdate" },
        { &h_main_countdown,   0x770bf0u, (void *)hook_main_countdown_update, (void **)&orig_main_countdown_update, "MainRaceCountdown.Update" },
        { &h_headstart_countdown, 0x5d8df4u, (void *)hook_headstart_countdown_update, (void **)&orig_headstart_countdown_update, "HeadstartRaceCountdown.Update" },
        { &h_handle_inputs,    0x748780u, (void *)hook_handle_inputs,    (void **)&orig_handle_inputs,    "CarPhysics.HandleInputs" },
        { &h_show_finish_text, 0x89cf70u, (void *)hook_show_finish_text,  (void **)&orig_show_finish_text, "RaceCentreMessaging.ShowFinishText" },
        { &h_car_select_update, 0x74fc0cu, (void *)hook_car_select_update, (void **)&orig_car_select_update, "CarSelectScreen.Update" },
        { &h_event_panel_selected, 0x8c2994u, (void *)hook_event_pane_selected, (void **)&orig_event_pane_selected, "EventPane.OnEventSelected" },
        { &h_map_activate,        0x72e47cu, (void *)hook_map_activate,        (void **)&orig_map_activate,        "CareerModeMapScreen.OnActivate" },
        { &h_map_deactivate,      0x72f63cu, (void *)hook_map_deactivate,      (void **)&orig_map_deactivate,      "CareerModeMapScreen.OnDeactivate" },
        { &h_map_event_selected,  0x7339a8u, (void *)hook_map_event_selected,  (void **)&orig_map_event_selected,  "CareerModeMapScreen.OnEventSelected" },
    };
    for (size_t i = 0; i < sizeof(defs) / sizeof(defs[0]); i++) {
        /* The _ex variant publishes the trampoline into the orig_* slot before
         * patching the target, so a concurrent UnityMain call can never enter
         * a replacement while its original pointer is still NULL. */
        int rc = mod_hook_install_b_offset_ex(defs[i].hook, defs[i].offset,
                                              defs[i].replacement, defs[i].orig_slot);
        if (rc == 0) LOGI("hook %s @0x%x OK", defs[i].name, defs[i].offset);
        else LOGE("hook %s @0x%x FAIL rc=%d", defs[i].name, defs[i].offset, rc);
    }

    /* Install the end-of-frame boundary hook last and only enable JNI
     * dispatch once it is live. */
    int rc = mod_hook_install_b_offset_ex(&h_screen_manager_late_update, 0x70f0ecu,
                                          (void *)hook_screen_manager_late_update,
                                          (void **)&orig_screen_manager_late_update);
    if (rc == 0) {
        __atomic_store_n(&g_dispatch_ready, 1, __ATOMIC_RELEASE);
        LOGI("hook ScreenManager.LateUpdate @0x70f0ec OK");
    } else {
        LOGE("hook ScreenManager.LateUpdate @0x70f0ec FAIL rc=%d", rc);
    }
}

static void ensure_init(void) {
    if (__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE)) return;
    pthread_mutex_lock(&g_init_mu);
    if (__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE)) {
        pthread_mutex_unlock(&g_init_mu);
        return;
    }
    uintptr_t base = mod_find_libil2cpp_base();
    if (!base) {
        pthread_mutex_unlock(&g_init_mu);
        return;
    }
    g_base = base;
    LOGI("libil2cpp base = 0x%lx", (unsigned long)base);
    install_hooks();
    apply_flag_patches();
    __atomic_store_n(&g_initialized, 1, __ATOMIC_RELEASE);
    pthread_mutex_unlock(&g_init_mu);
}

/* nativeInit runs in Activity.onCreate, often before libil2cpp.so is loaded.
 * Wait briefly in a detached thread so selection/map hooks are installed as
 * soon as the library appears instead of only after the first UI click. */
static void *init_wait_thread(void *arg) {
    (void)arg;
    for (int i = 0; i < 3000; i++) {
        if (__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE)) break;
        if (mod_find_libil2cpp_base()) {
            ensure_init();
            if (__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE)) break;
        }
        usleep(10000);
    }
    return NULL;
}

static void ensure_init_async(void) {
    if (__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE)) return;
    if (__atomic_exchange_n(&g_init_wait_started, 1, __ATOMIC_ACQ_REL)) return;
    pthread_t th;
    if (pthread_create(&th, NULL, init_wait_thread, NULL) != 0) {
        __atomic_store_n(&g_init_wait_started, 0, __ATOMIC_RELEASE);
    } else {
        pthread_detach(th);
    }
}

/* ------------------------------------------------------------------ */
/* JNI entry points                                                    */
/* ------------------------------------------------------------------ */
static int rm_ready_or_init(void) {
    if (!__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE))
        ensure_init();
    return __atomic_load_n(&g_dispatch_ready, __ATOMIC_ACQUIRE)
               ? RM_RC_OK
               : RM_RC_DISPATCH_NOT_READY;
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeInit(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    ensure_init();
    ensure_init_async();
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeSetFlag(JNIEnv *env, jclass cls, jint id, jint value) {
    (void)env;
    (void)cls;
    if (id < 0 || id >= 32) return;
    __atomic_store_n(&g_flags[(int)id], value ? 1 : 0, __ATOMIC_RELEASE);
    if (!__atomic_load_n(&g_initialized, __ATOMIC_ACQUIRE)) ensure_init();
    int rc = rm_dispatch_sync(OP_APPLY_FLAG_PATCHES, 0, 0, NULL);
    if (rc == RM_RC_DISPATCH_NOT_READY) {
        /* Dispatch is unavailable during early startup (or if the
         * ScreenManager.LateUpdate hook failed to install): apply directly,
         * serialized by g_patch_mu. */
        apply_flag_patches();
    }
}

JNIEXPORT jint JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetFlag(JNIEnv *env, jclass cls, jint id) {
    (void)env;
    (void)cls;
    if (id < 0 || id >= 32) return 0;
    return __atomic_load_n(&g_flags[(int)id], __ATOMIC_RELAXED);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeSetNumber(JNIEnv *env, jclass cls, jint id, jint value) {
    (void)env;
    (void)cls;
    if (id >= 0 && id < 32)
        __atomic_store_n(&g_numbers[(int)id], value, __ATOMIC_RELAXED);
}

JNIEXPORT jint JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetCarCount(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return g_car_count;
    rm_dispatch_sync(OP_REFRESH_CARS, 0, 0, NULL);
    return g_car_count;
}

JNIEXPORT jstring JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetCarName(JNIEnv *env, jclass cls, jint idx) {
    (void)cls;
    if (!env) return NULL;
    if (rm_ready_or_init() != 0) return NULL;
    if (!__atomic_load_n(&g_cars_built, __ATOMIC_ACQUIRE))
        rm_dispatch_sync(OP_REFRESH_CARS, 0, 0, NULL);
    if (idx < 0 || idx >= g_car_count) return NULL;
    return (*env)->NewStringUTF(env, g_cars[idx].display);
}

JNIEXPORT jint JNICALL
Java_com_bossalien_racer01_ModMenu_nativeIsCarOwned(JNIEnv *env, jclass cls, jint idx) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return 0;
    if (!__atomic_load_n(&g_state_valid, __ATOMIC_ACQUIRE))
        rm_dispatch_sync(OP_REFRESH_CARS, 0, 0, NULL);
    if (idx < 0 || idx >= RM_MAX_CARS) return 0;
    return __atomic_load_n(&g_car_owned[idx], __ATOMIC_RELAXED) ? 1 : 0;
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGiveCar(JNIEnv *env, jclass cls, jint idx) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_GIVE_CAR, idx, 0, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeRevokeCar(JNIEnv *env, jclass cls, jint idx) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_REVOKE_CAR, idx, 0, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGiveAllCars(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_GIVE_ALL_CARS, 0, 0, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeRevokeAllCars(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_REVOKE_ALL_CARS, 0, 0, NULL);
}

static const char *g_upgrade_names[RM_UPGRADE_COUNT] = {
    "Engine", "Turbo", "Intake", "Nitrous", "Body", "Tires", "Transmission"
};

JNIEXPORT jint JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetUpgradeCount(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    return RM_UPGRADE_COUNT;
}

JNIEXPORT jstring JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetUpgradeName(JNIEnv *env, jclass cls, jint idx) {
    (void)cls;
    if (!env || idx < 0 || idx >= RM_UPGRADE_COUNT) return NULL;
    return (*env)->NewStringUTF(env, g_upgrade_names[idx]);
}

JNIEXPORT jint JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetUpgradeLevel(JNIEnv *env, jclass cls, jint idx) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return 0;
    if (!__atomic_load_n(&g_state_valid, __ATOMIC_ACQUIRE))
        rm_dispatch_sync(OP_REFRESH_CARS, 0, 0, NULL);
    if (idx < 0 || idx >= RM_UPGRADE_COUNT) return 0;
    return __atomic_load_n(&g_upg_levels[idx], __ATOMIC_RELAXED);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeSetUpgradeLevel(JNIEnv *env, jclass cls, jint idx, jint level) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_SET_UPGRADE_LEVEL, idx, level, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGiveAllUpgrades(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_GIVE_ALL_UPGRADES, 0, 0, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeRevokeAllUpgrades(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_REVOKE_ALL_UPGRADES, 0, 0, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGiveAllCarsUpgrades(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_GIVE_ALL_CARS_UPGRADES, 0, 0, NULL);
}

JNIEXPORT void JNICALL
Java_com_bossalien_racer01_ModMenu_nativeRevokeAllCarsUpgrades(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    if (rm_ready_or_init() != 0) return;
    rm_dispatch_sync(OP_REVOKE_ALL_CARS_UPGRADES, 0, 0, NULL);
}

JNIEXPORT jint JNICALL
Java_com_bossalien_racer01_ModMenu_nativeInstantProgress(JNIEnv *env, jclass cls) {
    (void)env;
    (void)cls;
    LOGI("nativeInstantProgress called");
    if (rm_ready_or_init() != RM_RC_OK) {
        LOGE("nativeInstantProgress not ready (dispatch not initialized)");
        return RM_RC_DISPATCH_NOT_READY;
    }
    int result = 0;
    int rc = rm_dispatch_sync(OP_INSTANT_PROGRESS, 0, 0, &result);
    if (rc != RM_RC_OK) {
        /* rc is either an action result (e.g. -4 = not on map/cutscene,
         * -1 = no event) or a dispatcher code (-10..-15, distinct set), so
         * Smali's -4 mapping can never be confused with a dispatch timeout. */
        LOGE("nativeInstantProgress dispatch rc=%d", rc);
        return rc;
    }
    LOGI("nativeInstantProgress result=%d", result);
    return result;
}

JNIEXPORT jstring JNICALL
Java_com_bossalien_racer01_ModMenu_nativeGetSelectedCarName(JNIEnv *env, jclass cls) {
    (void)cls;
    if (!env) return NULL;
    if (rm_ready_or_init() != 0) return NULL;
    if (!__atomic_load_n(&g_state_valid, __ATOMIC_ACQUIRE))
        rm_dispatch_sync(OP_REFRESH_CARS, 0, 0, NULL);
    char buf[192];
    pthread_mutex_lock(&g_selected_mu);
    memcpy(buf, g_selected_name, sizeof(buf));
    pthread_mutex_unlock(&g_selected_mu);
    return (*env)->NewStringUTF(env, buf);
}
