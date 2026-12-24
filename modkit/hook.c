#include "hook.h"
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <link.h>
#include <stdio.h>

static uintptr_t g_libil2cpp_base = 0;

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

int mod_make_writable(uintptr_t addr, size_t len) {
    long ps = sysconf(_SC_PAGESIZE);
    if (ps <= 0) ps = 4096;
    uintptr_t start = addr & ~(uintptr_t)(ps - 1);
    uintptr_t end = (addr + len + ps - 1) & ~(uintptr_t)(ps - 1);
    if (mprotect((void *)start, end - start, PROT_READ | PROT_WRITE | PROT_EXEC) != 0)
        return -1;
    return 0;
}

int mod_patch_words(uint32_t offset, const uint32_t *words, size_t count, uint32_t *out_orig) {
    uintptr_t base = mod_find_libil2cpp_base();
    if (!base) return -1;
    uintptr_t addr = base + offset;
    if (mod_make_writable(addr, count * 4) != 0) return -2;
    if (out_orig) memcpy(out_orig, (void *)addr, count * 4);
    memcpy((void *)addr, words, count * 4);
    __builtin___clear_cache((char *)addr, (char *)(addr + count * 4));
    return 0;
}

int mod_hook_install(ModHook *h, uintptr_t target, void *replacement) {
    if (!h || !target || !replacement) return -1;
    memset(h, 0, sizeof(*h));
    h->target = target;
    memcpy(h->orig, (void *)target, 16);
    uint32_t *ins = (uint32_t *)h->orig;
    for (int i = 0; i < 4; i++) {
        if (is_pcrel(ins[i])) return -2;
    }
    long ps = sysconf(_SC_PAGESIZE);
    if (ps <= 0) ps = 4096;
    h->tramp = (uint8_t *)mmap(NULL, (size_t)ps, PROT_READ | PROT_WRITE | PROT_EXEC,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (h->tramp == MAP_FAILED) { h->tramp = 0; return -3; }
    memcpy(h->tramp, h->orig, 16);
    uint32_t *t = (uint32_t *)(h->tramp + 16);
    t[0] = 0x58000051u; /* ldr x17, #8 */
    t[1] = 0xD61F0220u; /* br x17 */
    uint64_t back = (uint64_t)(target + 16);
    memcpy(h->tramp + 24, &back, 8);

    uint8_t patch[16];
    uint32_t *p = (uint32_t *)patch;
    p[0] = 0x58000051u;
    p[1] = 0xD61F0220u;
    uint64_t rep = (uint64_t)replacement;
    memcpy(patch + 8, &rep, 8);

    if (mod_make_writable(target, 16) != 0) return -4;
    memcpy((void *)target, patch, 16);
    __builtin___clear_cache((char *)target, (char *)(target + 16));
    h->installed = 1;
    return 0;
}

int mod_hook_install_offset(ModHook *h, uint32_t offset, void *replacement) {
    uintptr_t base = mod_find_libil2cpp_base();
    if (!base) return -100;
    return mod_hook_install(h, base + offset, replacement);
}

static void *mod_alloc_near(uintptr_t target, size_t size) {
    long ps = sysconf(_SC_PAGESIZE);
    if (ps <= 0) ps = 4096;
    if (size < (size_t)ps) size = (size_t)ps;
    uintptr_t base = target & ~(uintptr_t)(ps - 1);
    const int64_t max_dist = 0x7800000LL; /* 120 MiB */
    const uintptr_t step = 0x10000;        /* 64 KiB */
    for (uintptr_t d = step; d < (uintptr_t)max_dist; d += step) {
        for (int dir = 1; dir >= -1; dir -= 2) {
            uintptr_t hint = dir > 0 ? base + d : base - d;
            if (hint < 0x10000 || hint > (uintptr_t)-0x100000) continue;
            void *p = mmap((void *)hint, size, PROT_READ | PROT_WRITE | PROT_EXEC,
                           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED) continue;
            int64_t dist = (int64_t)((uintptr_t)p) - (int64_t)target;
            if (dist > -max_dist && dist < max_dist) {
                uintptr_t rel = (dir > 0) ? ((uintptr_t)p - target) : (target - (uintptr_t)p);
                (void)rel;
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
    uint32_t ins = *(uint32_t *)target;
    h->orig_insn = ins;
    memcpy(h->orig, (void *)target, 4);
    if (is_pcrel(ins)) return -2;
    uint8_t *page = (uint8_t *)mod_alloc_near(target, 4096);
    if (!page) return -3;
    h->page = page;
    /* relay at +0: absolute jump to C replacement */
    uint32_t *relay = (uint32_t *)page;
    relay[0] = 0x58000051u; /* ldr x17, #8 */
    relay[1] = 0xD61F0220u; /* br x17 */
    uint64_t rep = (uint64_t)replacement;
    memcpy(page + 8, &rep, 8);
    /* trampoline at +0x20: original first instruction, then absolute jump to target+4 */
    uint8_t *tr = page + 0x20;
    memcpy(tr, &ins, 4);
    uint32_t *ti = (uint32_t *)(tr + 4);
    ti[0] = 0x58000051u;
    ti[1] = 0xD61F0220u;
    uint64_t back = (uint64_t)(target + 4);
    memcpy(tr + 12, &back, 8);
    h->tramp = tr;
    /* patch target first instruction with B <relay> */
    int64_t delta = (int64_t)((uintptr_t)page - target);
    if (delta > 0x7FFFFFCLL || delta < -0x8000000LL) {
        munmap(page, 4096);
        h->page = 0; h->tramp = 0;
        return -4;
    }
    uint32_t imm = (uint32_t)((delta >> 2) & 0x03FFFFFFu);
    uint32_t branch = 0x14000000u | imm;
    if (mod_make_writable(target, 4) != 0) return -5;
    /* Publish the trampoline before the target can branch to the replacement. */
    if (orig_out) __atomic_store_n(orig_out, (void *)tr, __ATOMIC_RELEASE);
    *(uint32_t *)target = branch;
    __builtin___clear_cache((char *)page, (char *)(page + 0x40));
    __builtin___clear_cache((char *)target, (char *)(target + 4));
    h->installed = 1;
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
