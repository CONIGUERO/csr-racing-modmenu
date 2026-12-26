# Resource Manager main-thread dispatch (libil2cpp.so, arm64, CSR 5.1.5)

> **Final implementation note:** The code in `modkit/modmenu.c` now drains the
> command queue at the `ScreenManager.LateUpdate` (`0x70f0ec`) per-frame boundary
> (after the original method returns), not inside `Time.get_deltaTime`. Draining
> from `deltaTime` could run `instant_progress_action()` mid-Update while an
> arbitrary caller continued against mutated scene state. The command condvar is
> initialized with `CLOCK_MONOTONIC` (`pthread_condattr_setclock`), deadlines use
> `clock_gettime(CLOCK_MONOTONIC, ...)`, and dispatcher timeout/failure codes
> (-10..-15) are disjoint from action results (-1..-4). Earlier sections below
> are the original design notes that led to this final implementation. The
> Android-side UI that invokes these JNI actions is maintained as Java source at
> `modmenu/src/com/bossalien/racer01/ModMenu.java`.

## 1. Existing hook mechanism constraints (`work/modkit/hook.c`)

- `mod_hook_install_b(h, target, replacement)` patches **one 4-byte word** at `target` with `B <relay>`. Requirements:
  - `target` 4-byte aligned.
  - First instruction must not be PC-relative (tested by `is_pcrel`: B/BL, B.cond, CBZ/CBNZ, TBZ/TBNZ, ADR/ADRP, LDR literal). `0x14000000`-style branches are rejected.
  - A relay+trampoline page is `mmap`'d with `PROT_READ|WRITE|EXEC` within ±120 MiB of target (`mod_alloc_near`). Relay at page+0 uses `ldr x17,#8; br x17` (absolute 64-bit jump to C replacement, so replacement may live in `libmodmenu.so` anywhere). Trampoline at page+0x20 contains the original first instruction, then `ldr x17,#8; br x17` back to `target+4`.
  - Branch range is ±128 MiB; `mod_alloc_near` searches ±120 MiB in 64 KiB steps (both directions), returns -4 if outside.
  - Patch writes one aligned 32-bit store without stopping threads, then `__builtin___clear_cache`. This is the mechanism already used by all current hooks in `modmenu.c`; install once during `ensure_init()` before/at startup, not repeatedly.
- Trampoline call: after `mod_hook_install_b_offset(&h, 0xOFFSET, (void*)hook_fn)`, cast `h.tramp` to the original function pointer and call it from the replacement to run original prologue/body. The original first instruction is executed by the trampoline, then execution continues at `target+4`, so replacement must have the same ABI signature.

## 2. Recommended per-frame target: `UnityEngine.Time.get_deltaTime`

| Item | Value |
|---|---|
| Method | `UnityEngine.Time.get_deltaTime` (`method_map.txt`, line ~29632) |
| Offset from libil2cpp base | **`0x1129010`** (also ELF vaddr; first PT_LOAD has Offset==VirtAddr) |
| First 16 bytes (LE) | `f4 4f be a9  fd 7b 01 a9  fd 43 00 91  ff 43 00 d1` |
| First 16 bytes (words) | `0xa9be4ff4, 0xa9017bfd, 0x910043fd, 0xd10043ff` |
| Prologue | `stp x20,x19,[sp,#-0x20]!` / `stp x29,x30,[sp,#0x10]` / `add x29,sp,#0x10` / `sub sp,sp,#0x10` |
| PC-relative in first 4 bytes? | **No** (`stp`, safe for 4-byte B hook). All 4 words are non-PC-relative too, so 16-byte `mod_hook_install` would also accept it. |
| ABI | AArch64 AAPCS64. Static no-arg method returning `float` in **s0**. Call sites set `x0=x1=0` as placeholders; wrapper ignores them. |
| Body | Lazily resolves icall via `il2cpp_resolve_icall` (cached at data `0x1964000+0x788`), then tail-calls resolved pointer with `br x0`. Not a trivial `ret`. |
| Replacement signature | `static float hook_get_delta_time(void)` |
| Original call | `static float (*orig_delta)(void); ... orig_delta = (float(*)(void))h_frame.tramp;` then `return orig_delta();` |

Why this target:
- 194 call references across 145 functions (`kuna xrefs --to 0x1129010 --kind call`), ~123 of them Update/LateUpdate/update helpers. They span **both** frontend/menus (`HomeScreen`, `GarageCameraManager.Update`, `UIManager`-adjacent UI, `NavBarAnimationManager.Update`, `CareerModeMapScreen`, loading screens, `MenuAudio.Update`) and **race** (`RaceCarVisuals.Update`, `RaceCrowdsManager.Update`, `RaceReCommon.Update`, `RaceHUD` animations, camera/tachometer/effects updates). At least one caller runs nearly every frame in both states, so the hook fires every frame in menus and race.
- Hooking at the managed icall wrapper captures every managed `Time.deltaTime` access regardless of Unity version/icall resolution. First-call resolution is handled correctly through the trampoline (trampoline executes original `stp`, resumes at `0x1129014`, wrapper resolves/returns normally; `br x0` returns to the C replacement).
- Existing mod hooks are on unrelated offsets; no overlap with `0x1129010`.

Candidate comparison:
- `UnityEngine.Time.get_time` `0x1128f58`, `get_frameCount` `0x1129258`, `get_realtimeSinceStartup` `0x11292b4`: same safe wrapper pattern, but far fewer callers (frameCount 8 refs, realtimeSinceStartup 19 refs) and mostly concentrated in `UIManager.Update`; less guaranteed across all states.
- `UnityEngine.Input.*` (`0xebd4ec`+): only called when input is polled; not reliable every frame in race/menus.
- `UnityEngine.Application.*` (`0xeb10b8`+): event/query functions, not per-frame.
- `UIManager.Update` `0xb7e140` (first bytes `f4 4f be a9 fd 7b 01 a9 fd 43 00 91 f3 03 00 aa`, safe): NGUI input manager likely once/frame in all scenes, but a `MonoBehaviour` object whose presence/enabled state cannot be proven from static code for every scene; also its signature requires forwarding `self` (`void (*)(void*)`). Use only as secondary option if profiling shows `get_deltaTime` hook overhead matters.
- No exported Unity player-loop function exists in `libil2cpp.so` (only IL2CPP API/Unwind/UnityAds exports).

Overhead note: `get_deltaTime` may be called tens of times per frame. Keep the hook fast path to an atomic check plus `orig_delta()`; drain only when work is pending.

## 3. Exported IL2CPP API symbols (`readelf -Ws lib/arm64-v8a/libil2cpp.so`)

All are `GLOBAL DEFAULT FUNC` in `.dynsym`, offsets from libil2cpp base (thunks `b` to implementation):

| Symbol | Offset |
|---|---:|
| `il2cpp_domain_get` | `0x11b5780` |
| `il2cpp_domain_assembly_open` | `0x11b5784` |
| `il2cpp_assembly_get_image` | `0x11b540c` |
| `il2cpp_class_from_name` | `0x11b5434` |
| `il2cpp_class_get_method_from_name` | `0x11b545c` |
| `il2cpp_runtime_invoke` | `0x11b59d8` |
| `il2cpp_runtime_invoke_convert_args` | `0x11b59bc` |
| `il2cpp_object_new` | `0x11b5974` |
| `il2cpp_string_new` | `0x11b5a0c` |
| `il2cpp_string_new_wrapper` | `0x11b5a10` |
| `il2cpp_string_new_utf16` | `0x11b5a14` |
| `il2cpp_string_new_len` | `0x11b5a18` |
| `il2cpp_gchandle_new` | `0x11b58ac` |
| `il2cpp_gchandle_get_target` | `0x11b58bc` |
| `il2cpp_gchandle_free` | `0x11b58c0` |
| `il2cpp_field_static_get_value` / `set_value` | `0x11b588c` / `0x11b5890` |
| `il2cpp_field_get_value` / `set_value` | `0x11b5878` / `0x11b5884` |
| `il2cpp_resolve_icall` | `0x11b53dc` |
| **`il2cpp_thread_attach`** | **`0x11b5a30`** (exists; thunk to `0x11b9140`) |
| `il2cpp_thread_detach` | `0x11b5a34` |
| `il2cpp_thread_current` | `0x11b5a2c` |
| `il2cpp_is_vm_thread` | `0x11b5a3c` |

`il2cpp_thread_attach` exists and takes standard `Il2CppDomain*` (from `il2cpp_domain_get()`), returns `Il2CppThread*`. Implementation checks a TLS thread key and returns the existing thread if already attached; otherwise creates/registers an `Il2CppThread`.

**Feasibility as an alternative:** Technically possible: `dlopen`/base+offset, `il2cpp_thread_attach(il2cpp_domain_get())`, resolve class/method, `il2cpp_runtime_invoke`. However, it is **not recommended as the primary path**:
- Attaching does not make IL2CPP managed collections/Unity objects thread-safe. Mutating owned cars/upgrades lists/dictionaries concurrently with the main thread iterating/GC-scanning them is a data race and can crash or corrupt profiles.
- Attached threads participate in GC/stop-the-world coordination; keeping the Android UI thread blocked in a condition-variable wait while attached risks GC pause/latency/deadlock edge cases; must detach or keep consistent attachment state.
- Unity engine APIs called from attached UI thread are still off-main-thread and unsupported.
- It can serve as a fallback for pure managed calls only, or for bootstrapping if no frame hook is available — not for safe state mutation.

## 4. Recommended synchronous JNI action design

Use a single global command queue drained by the `Time.get_deltaTime` hook on the Unity main thread:

- **Queue**: fixed small array/ring of `Cmd` structs (e.g. 4–8 slots) or one active slot (Android UI thread is single-threaded, but ring is safer). Fields: `state` (`FREE/QUEUED/RUNNING/DONE/CANCELED`), `op`, `arg0..arg3`, `result`, `rc`, `seq`. Do not pass pointers to the JNI caller's stack.
- **Locking**: static `pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;` and `pthread_cond_t g_cv = PTHREAD_COND_INITIALIZER;` (optionally condattr `CLOCK_MONOTONIC`). Plus `volatile int g_has_pending` set/cleared under `g_mu` using `__atomic_store/load` for the hook fast path. Bionic libc provides pthreads; no extra link library needed (`-llog` already used).
- **JNI dispatch (`nativeRmAction(op, a0..a3)`)**:
  1. If current thread is Unity main thread (`tl_is_unity` TLS flag set by hook, or `gettid() == g_unity_tid`), **execute directly inline** instead of enqueueing/waiting — avoids self-deadlock if a managed callback ever calls JNI on the main thread.
  2. Otherwise allocate slot under `g_mu`, set `QUEUED`, set `g_has_pending=1`, compute `CLOCK_REALTIME`/`CLOCK_MONOTONIC` deadline + **2500–3000 ms**.
  3. `while (state == QUEUED || state == RUNNING) pthread_cond_timedwait(...)`; hook executes on Unity main thread, stores result, sets `DONE`, `pthread_cond_broadcast(&g_cv)`.
  4. On timeout: if still `QUEUED`, mark `CANCELED`; if already `RUNNING`, do not free/reuse the slot until hook finishes (let slot stay busy; return timeout/error to Java). Return result if `DONE`.
- **Hook drain**:
  - Hook runs `if (g_has_pending) drain_commands();` then `return orig_delta();`.
  - `drain_commands()` pops all `QUEUED` commands under `g_mu`, marks `RUNNING`, **releases mutex** before invoking IL2CPP/game functions (never hold mutex during managed calls or possible Java callbacks), reacquires mutex to store result, set `DONE`, `pthread_cond_broadcast`, then loops until queue empty and clears `g_has_pending` under mutex. Use a `__thread int tl_in_drain` guard so managed code called during drain that accesses `Time.deltaTime` does not recursively drain.
  - First hook invocation records main thread id: `static __thread int tl_is_unity;` set to 1, and `__atomic_store(&g_unity_tid, gettid(), __ATOMIC_RELEASE)` once (`gettid()` syscall; `pthread_equal(pthread_self(), ...)` also possible, but `gettid`/TLS is simpler on Android). This cached tid is also the identity comparison for JNI re-entrancy detection.
- **Getters**: Do not iterate/mutate IL2CPP lists/dicts on the Android UI thread. Either (a) run getters through the same synchronous queue to get a consistent snapshot, or (b) have the frame hook refresh a shadow cache of scalar values (`__atomic_store` ints/floats) each frame that JNI reads lock-free. Prefer shadow cache for frequently polled UI display; use queue for anything touching managed collections.

Caveats:
- Do not block forever; respect app pause/background (timeout + return error).
- Never hold `g_mu` while calling `il2cpp_runtime_invoke` / game methods; they may allocate, trigger GC, or call back into UI.
- Existing dynamic flag patches and hooks remain untouched; add this hook during `ensure_init()` only. One extra 4 KiB relay page at install.

## 5. Integration pseudocode with repo `ModHook` API

```c
static ModHook h_delta_time;
static float (*orig_delta_time)(void);
static volatile int g_has_pending = 0;
static volatile int g_unity_tid = 0;
static __thread int tl_is_unity = 0;
static __thread int tl_in_drain = 0;

typedef struct {
    volatile int state; /* 0 free, 1 queued, 2 running, 3 done, 4 canceled */
    int op, a0, a1, a2, a3;
    int rc, result;
} Cmd;
static Cmd g_cmds[8];
static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  g_cv = PTHREAD_COND_INITIALIZER;

static void exec_cmd(Cmd *c) {
    /* Runs on Unity main thread. Call IL2CPP APIs / game functions here. */
    c->result = 0; c->rc = 0;
    switch (c->op) {
        case OP_GIVE_CAR:    /* call ResourceManager/game give-car path via base+offset */ break;
        case OP_SET_UPGRADES:/* mutate owned-car/upgrade structures here */ break;
        default: c->rc = -1; break;
    }
}

static void drain_commands(void) {
    if (tl_in_drain) return;
    tl_in_drain = 1;
    for (;;) {
        Cmd *c = NULL;
        pthread_mutex_lock(&g_mu);
        for (int i = 0; i < 8; i++) {
            if (g_cmds[i].state == 1) { c = &g_cmds[i]; c->state = 2; break; }
        }
        if (!c) {
            __atomic_store_n(&g_has_pending, 0, __ATOMIC_RELEASE);
            pthread_mutex_unlock(&g_mu);
            break;
        }
        pthread_mutex_unlock(&g_mu);       /* never hold lock during managed work */
        exec_cmd(c);
        pthread_mutex_lock(&g_mu);
        c->state = 3;
        pthread_cond_broadcast(&g_cv);
        pthread_mutex_unlock(&g_mu);
    }
    tl_in_drain = 0;
}

static float hook_get_delta_time(void) {
    if (!tl_is_unity) {
        tl_is_unity = 1;
        __atomic_store_n(&g_unity_tid, (int)gettid(), __ATOMIC_RELEASE);
    }
    if (__atomic_load_n(&g_has_pending, __ATOMIC_ACQUIRE))
        drain_commands();
    return orig_delta_time();
}

/* In install_hooks()/ensure_init(): */
int rc = mod_hook_install_b_offset(&h_delta_time, 0x1129010u,
                                   (void *)hook_get_delta_time);
if (rc == 0)
    orig_delta_time = (float (*)(void))h_delta_time.tramp;
else
    LOGE("hook Time.get_deltaTime @0x1129010 FAIL rc=%d", rc);
```

JNI call side (sync):

```c
int rm_dispatch_sync(int op, int a0, int a1, int a2, int *out) {
    if (tl_is_unity ||
        (g_unity_tid && (int)gettid() == __atomic_load_n(&g_unity_tid, __ATOMIC_ACQUIRE))) {
        Cmd tmp = { .state = 2, .op = op, .a0 = a0, .a1 = a1, .a2 = a2 };
        exec_cmd(&tmp);
        if (out) *out = tmp.result;
        return tmp.rc;
    }
    pthread_mutex_lock(&g_mu);
    Cmd *c = NULL;
    for (int i = 0; i < 8; i++) if (g_cmds[i].state == 0) { c = &g_cmds[i]; break; }
    if (!c) { pthread_mutex_unlock(&g_mu); return -2; }
    *c = (Cmd){ .state = 1, .op = op, .a0 = a0, .a1 = a1, .a2 = a2 };
    __atomic_store_n(&g_has_pending, 1, __ATOMIC_RELEASE);
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += 2; /* 2-3 s timeout */
    int rc = 0;
    while (c->state == 1 || c->state == 2) {
        int wr = pthread_cond_timedwait(&g_cv, &g_mu, &ts);
        if (wr == ETIMEDOUT) {
            if (c->state == 1) { c->state = 0; rc = -3; }
            else { rc = -4; } /* running: leave slot until hook finishes */
            break;
        }
    }
    if (rc == 0) { rc = c->rc; if (out) *out = c->result; c->state = 0; }
    pthread_mutex_unlock(&g_mu);
    return rc;
}
```

## Final recommendation

Hook **`UnityEngine.Time.get_deltaTime` at libil2cpp offset `0x1129010`** using `mod_hook_install_b_offset` (4-byte `B`, first word `0xa9be4ff4`, safe non-PC-relative; trampoline `h.tramp` returns `float` in `s0`). Use it to drain a mutex/condvar-protected command queue on Unity's main thread, with `gettid`/`__thread` re-entrancy detection and 2–3 s timed waits. Do **not** rely on `il2cpp_thread_attach` for state mutation even though it is exported and callable; it does not provide main-thread safety for IL2CPP collections. Use main-thread queue dispatch (or per-frame shadow atomics for getters) for all Resource Manager actions.
