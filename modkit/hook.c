#include "hook.h"
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <link.h>
#include <stdio.h>

static uintptr_t g_libil2cpp_base = 0;

static long mod_page_size(void) {
    long ps = sysconf(_SC_PAGESIZE);
    return ps > 0 ? ps : 4096;
}

static int phdr_cb(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size; (void)data;
    if (info->dlpi_name && strstr(info->dlpi_name, "libil2cpp.so")) {
        g_libil2cpp_base = (uintptr_t)info->dlpi_addr;
        return 1;
    }
    return 0;
}

uintptr_t mod_find_libil2cpp_base(void) {
    if (g_libil2cpp_base) return g_libil2cpp_base;
    dl_iterate_phdr(phdr_cb, 0);
    return g_libil2cpp_base;
}

static int is_pcrel(uint32_t ins) {
    /* B / BL */
    if ((ins & 0x7C000000u) == 0x14000000u) return 1;
    /* B.cond */
    if ((ins & 0xFF000010u) == 0x54000000u) return 1;
    /* CBZ / CBNZ */
    if ((ins & 0x7E000000u) == 0x34000000u) return 1;
    /* TBZ / TBNZ */
    if ((ins & 0x7E000000u) == 0x36000000u) return 1;
    /* ADR / ADRP */
    if ((ins & 0x9F000000u) == 0x10000000u) return 1;
    if ((ins & 0x9F000000u) == 0x90000000u) return 1;
    /* LDR literal variants */
    if ((ins & 0x3B000000u) == 0x18000000u) return 1;
    return 0;
}

/* Read the current protection bits covering addr from /proc/self/maps.
 * Falls back to the usual code-page protection (R-X) if unavailable. */
static int mod_prot_from_maps(uintptr_t addr) {
    int prot = PROT_READ | PROT_EXEC;
    FILE *f = fopen("/proc/self/maps", "r");
    if (!f) return prot;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        unsigned long start = 0, end = 0;
        char perms[8] = {0};
        if (sscanf(line, "%lx-%lx %7s", &start, &end, perms) != 3)
            continue;
        if (addr >= (uintptr_t)start && addr < (uintptr_t)end) {
            int p = 0;
            if (perms[0] == 'r') p |= PROT_READ;
            if (perms[1] == 'w') p |= PROT_WRITE;
            if (perms[2] == 'x') p |= PROT_EXEC;
            prot = p;
            break;
        }
    }
    fclose(f);
    return prot;
}

static int mod_set_prot(uintptr_t addr, size_t len, int prot) {
    if (len == 0) return 0;
    long ps = mod_page_size();
    uintptr_t start = addr & ~(uintptr_t)(ps - 1);
    uintptr_t end = (addr + len + (uintptr_t)ps - 1) & ~(uintptr_t)(ps - 1);
    if (mprotect((void *)start, end - start, prot) != 0)
        return -1;
    return 0;
}

int mod_make_writable(uintptr_t addr, size_t len) {
    /* Low-level helper: makes the range RWX and leaves it that way.
     * Internal patchers use temporary permissions and restore them. */
    return mod_set_prot(addr, len, PROT_READ | PROT_WRITE | PROT_EXEC);
}

/* Temporarily make a code range writable/executable, saving its previous
 * protection so callers can restore it after patching and cache flushing. */
static int mod_make_writable_saved(uintptr_t addr, size_t len, int *orig_prot) {
    int prot = mod_prot_from_maps(addr);
    if (mod_set_prot(addr, len, PROT_READ | PROT_WRITE | PROT_EXEC) != 0)
        return -1;
    if (orig_prot) *orig_prot = prot;
    return 0;
}

static int mod_restore_prot(uintptr_t addr, size_t len, int orig_prot) {
    if (orig_prot == 0) orig_prot = PROT_READ | PROT_EXEC;
    return mod_set_prot(addr, len, orig_prot);
}

int mod_patch_words(uint32_t offset, const uint32_t *words, size_t count, uint32_t *out_orig) {
    uintptr_t base = mod_find_libil2cpp_base();
    if (!base) return -1;
    if (!words) return -1;
    if (count == 0) return 0;
    uintptr_t addr = base + offset;
    if (addr & 3) return -2;
    int orig_prot = 0;
    if (mod_make_writable_saved(addr, count * 4, &orig_prot) != 0) return -2;
    uint32_t *dst = (uint32_t *)addr;
    if (out_orig) {
        for (size_t i = 0; i < count; i++)
            out_orig[i] = __atomic_load_n(dst + i, __ATOMIC_RELAXED);
    }
    /* Write the trailing words first, then publish the entry word with release
     * ordering so no observer can see a new first instruction with stale tail
     * instructions. I-cache maintenance follows the final store. */
    for (size_t i = count - 1; i > 0; i--)
        __atomic_store_n(dst + i, words[i], __ATOMIC_RELAXED);
    __atomic_store_n(dst, words[0], __ATOMIC_RELEASE);
    __builtin___clear_cache((char *)addr, (char *)(addr + count * 4));
    if (mod_restore_prot(addr, count * 4, orig_prot) != 0) return -3;
    return 0;
}

static void build_abs_jump(uint32_t *dst, uint64_t addr) {
    dst[0] = 0x58000051u; /* ldr x17, #8 */
    dst[1] = 0xD61F0220u; /* br x17 */
    memcpy(dst + 2, &addr, 8);
}

int mod_hook_install(ModHook *h, uintptr_t target, void *replacement) {
    if (!h || !target || !replacement || (target & 3)) return -1;
    memset(h, 0, sizeof(*h));
    h->target = target;
    uint32_t *tw = (uint32_t *)target;
    uint32_t ins[4];
    for (int i = 0; i < 4; i++)
        ins[i] = __atomic_load_n(tw + i, __ATOMIC_RELAXED);
    memcpy(h->orig, ins, 16);
    for (int i = 0; i < 4; i++) {
        if (is_pcrel(ins[i])) return -2;
    }
    long ps = mod_page_size();
    uint8_t *tramp = (uint8_t *)mmap(NULL, (size_t)ps, PROT_READ | PROT_WRITE,
                                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (tramp == MAP_FAILED) return -3;
    memcpy(tramp, h->orig, 16);
    uint32_t *t = (uint32_t *)(tramp + 16);
    build_abs_jump(t, (uint64_t)(target + 16));
    /* Make the trampoline instructions visible and cache-flushed before it
     * can be reached through the target patch, then lock it down R-X. */
    __builtin___clear_cache((char *)tramp, (char *)(tramp + ps));
    if (mprotect(tramp, (size_t)ps, PROT_READ | PROT_EXEC) != 0) {
        munmap(tramp, (size_t)ps);
        return -3;
    }
    h->tramp = tramp;

    uint32_t patch[4];
    build_abs_jump(patch, (uint64_t)replacement);

    int orig_prot = 0;
    if (mod_make_writable_saved(target, 16, &orig_prot) != 0) {
        munmap(tramp, (size_t)ps);
        h->tramp = NULL;
        return -4;
    }
    /* Tail words and literal first, then atomically publish the first
     * instruction with release ordering; flush I-cache after the store. */
    __atomic_store_n(tw + 1, patch[1], __ATOMIC_RELAXED);
    __atomic_store_n(tw + 2, patch[2], __ATOMIC_RELAXED);
    __atomic_store_n(tw + 3, patch[3], __ATOMIC_RELAXED);
    __atomic_store_n(tw, patch[0], __ATOMIC_RELEASE);
    __builtin___clear_cache((char *)target, (char *)(target + 16));
    int rprot = mod_restore_prot(target, 16, orig_prot);
    h->installed = 1;
    if (rprot != 0) return -6;
    return 0;
}

int mod_hook_install_offset(ModHook *h, uint32_t offset, void *replacement) {
    uintptr_t base = mod_find_libil2cpp_base();
    if (!base) return -100;
    return mod_hook_install(h, base + offset, replacement);
}

static void *mod_alloc_near(uintptr_t target, size_t size) {
    long ps = mod_page_size();
    if (size < (size_t)ps) size = (size_t)ps;
    uintptr_t base = target & ~(uintptr_t)(ps - 1);
    const int64_t max_dist = 0x7800000LL; /* 120 MiB */
    const uintptr_t step = 0x10000;        /* 64 KiB */
    for (uintptr_t d = step; d < (uintptr_t)max_dist; d += step) {
        for (int dir = 1; dir >= -1; dir -= 2) {
            uintptr_t hint = dir > 0 ? base + d : base - d;
            if (hint < 0x10000 || hint > (uintptr_t)-0x100000) continue;
            /* Allocate writable only; callers fill, flush, then mprotect R-X. */
            void *p = mmap((void *)hint, size, PROT_READ | PROT_WRITE,
                           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED) continue;
            int64_t dist = (int64_t)((uintptr_t)p) - (int64_t)target;
            if (dist > -max_dist && dist < max_dist) {
                return p;
            }
            munmap(p, size);
        }
    }
    return NULL;
}

int mod_hook_install_b_ex(ModHook *h, uintptr_t target, void *replacement, void **orig_out) {
    if (!h || !target || !replacement || (target & 3)) return -1;
    memset(h, 0, sizeof(*h));
    h->target = target;
    uint32_t ins = __atomic_load_n((const uint32_t *)target, __ATOMIC_RELAXED);
    h->orig_insn = ins;
    memcpy(h->orig, &ins, 4);
    if (is_pcrel(ins)) return -2;
    long ps = mod_page_size();
    uint8_t *page = (uint8_t *)mod_alloc_near(target, (size_t)ps);
    if (!page) return -3;
    /* relay at +0: absolute jump to C replacement */
    build_abs_jump((uint32_t *)page, (uint64_t)replacement);
    /* trampoline at +0x20: original first instruction, then absolute jump to target+4 */
    uint8_t *tr = page + 0x20;
    memcpy(tr, &ins, 4);
    build_abs_jump((uint32_t *)(tr + 4), (uint64_t)(target + 4));

    int64_t delta = (int64_t)((uintptr_t)page - target);
    if (delta > 0x7FFFFFCLL || delta < -0x8000000LL) {
        munmap(page, (size_t)ps);
        return -4;
    }
    uint32_t imm = (uint32_t)((delta >> 2) & 0x03FFFFFFu);
    uint32_t branch = 0x14000000u | imm;

    /* Flush the relay/trampoline contents while RW, then make the page R-X
     * before it can be reached from the target patch. */
    __builtin___clear_cache((char *)page, (char *)(page + ps));
    if (mprotect(page, (size_t)ps, PROT_READ | PROT_EXEC) != 0) {
        munmap(page, (size_t)ps);
        return -3;
    }

    int orig_prot = 0;
    if (mod_make_writable_saved(target, 4, &orig_prot) != 0) {
        munmap(page, (size_t)ps);
        return -5;
    }
    /* Publish the trampoline before the target can branch to the replacement. */
    if (orig_out) __atomic_store_n(orig_out, (void *)tr, __ATOMIC_RELEASE);
    __atomic_store_n((uint32_t *)target, branch, __ATOMIC_RELEASE);
    __builtin___clear_cache((char *)target, (char *)(target + 4));
    int rprot = mod_restore_prot(target, 4, orig_prot);
    h->page = page;
    h->tramp = tr;
    h->installed = 1;
    if (rprot != 0) return -6;
    return 0;
}

int mod_hook_install_b(ModHook *h, uintptr_t target, void *replacement) {
    return mod_hook_install_b_ex(h, target, replacement, NULL);
}

int mod_hook_install_b_offset_ex(ModHook *h, uint32_t offset, void *replacement, void **orig_out) {
    uintptr_t base = mod_find_libil2cpp_base();
    if (!base) return -100;
    return mod_hook_install_b_ex(h, base + offset, replacement, orig_out);
}

int mod_hook_install_b_offset(ModHook *h, uint32_t offset, void *replacement) {
    return mod_hook_install_b_offset_ex(h, offset, replacement, NULL);
}
