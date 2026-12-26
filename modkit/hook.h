#ifndef MODKIT_HOOK_H
#define MODKIT_HOOK_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct ModHook {
    uintptr_t target;
    uint8_t orig[16];
    uint32_t orig_insn;
    uint8_t *page;   /* nearby relay/trampoline mapping base (4-byte B hooks) */
    uint8_t *tramp;  /* callable original-code trampoline */
    int installed;
} ModHook;

uintptr_t mod_find_libil2cpp_base(void);
/* 16-byte absolute stub hook (rejects PC-relative instructions in the first
 * 16 bytes). The trampoline page is filled while RW, I-cache flushed, then
 * mprotect'd R-X before the target is patched. The target patch is published
 * word-wise with release ordering, I-cache flushed after the store, and each
 * target page's original protections are restored. On failure, the
 * trampoline mapping is unmapped and h->tramp is cleared. Returns 0 on
 * success; negative on error (-1 bad args, -2 PC-relative, -3 mapping/prot,
 * -4 target write-protect failed, -6 target protection restore failed). */
int mod_hook_install(ModHook *h, uintptr_t target, void *replacement);
/* Convenience using offset from libil2cpp base. Returns 0 on success. */
int mod_hook_install_offset(ModHook *h, uint32_t offset, void *replacement);
/* 4-byte branch hook: safe even when the next function starts 8 bytes later.
 * The nearby relay+trampoline page is allocated RW, filled, I-cache flushed,
 * and mprotect'd R-X BEFORE the target is patched. _ex publishes the
 * trampoline pointer into *orig_out with release ordering BEFORE atomically
 * patching the target with a release branch store; the target I-cache is
 * flushed after that store and each target page's original protections are
 * restored. Another thread calling the target after the patch therefore
 * cannot enter the replacement while the original pointer is still NULL.
 * Any failure after mmap unmaps the page, leaves *orig_out unmodified, and
 * leaves h->page/h->tramp NULL. Returns 0 on success; negative on error
 * (-1 bad args, -2 PC-relative, -3 mapping/prot, -4 branch out of range,
 * -5 target write-protect failed, -6 target protection restore failed). */
int mod_hook_install_b_ex(ModHook *h, uintptr_t target, void *replacement, void **orig_out);
int mod_hook_install_b(ModHook *h, uintptr_t target, void *replacement);
int mod_hook_install_b_offset_ex(ModHook *h, uint32_t offset, void *replacement, void **orig_out);
int mod_hook_install_b_offset(ModHook *h, uint32_t offset, void *replacement);
/* Low-level helper: makes the page range RWX and leaves it that way.
 * Callers must restore protections themselves; hook/patch APIs above do. */
int mod_make_writable(uintptr_t addr, size_t len);
/* Patches count 32-bit words at libil2cpp base+offset without relying on
 * memcpy: out_orig (if non-NULL) is populated with explicit 32-bit atomic
 * loads; trailing words are written first and the first word is published
 * with release ordering; I-cache is flushed after the stores and each target
 * page's original protection is restored. Returns 0 on success; negative on
 * error (-1 base/args, -2 alignment/oversized/write-protect failed, -3 restore
 * failed). */
int mod_patch_words(uint32_t offset, const uint32_t *words, size_t count, uint32_t *out_orig);

#ifdef __cplusplus
}
#endif
#endif
