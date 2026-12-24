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
    uint8_t *page;
    uint8_t *tramp;
    int installed;
} ModHook;

uintptr_t mod_find_libil2cpp_base(void);
int mod_hook_install(ModHook *h, uintptr_t target, void *replacement);
/* Convenience using offset from libil2cpp base. Returns 0 on success. */
int mod_hook_install_offset(ModHook *h, uint32_t offset, void *replacement);
/* 4-byte branch hook: safe even when the next function starts 8 bytes later.
 * _ex publishes the trampoline pointer into *orig_out BEFORE patching the
 * target, so another thread calling the target immediately after the patch
 * cannot enter the replacement while the original pointer is still NULL. */
int mod_hook_install_b_ex(ModHook *h, uintptr_t target, void *replacement, void **orig_out);
int mod_hook_install_b(ModHook *h, uintptr_t target, void *replacement);
int mod_hook_install_b_offset_ex(ModHook *h, uint32_t offset, void *replacement, void **orig_out);
int mod_hook_install_b_offset(ModHook *h, uint32_t offset, void *replacement);
int mod_make_writable(uintptr_t addr, size_t len);
int mod_patch_words(uint32_t offset, const uint32_t *words, size_t count, uint32_t *out_orig);

#ifdef __cplusplus
}
#endif
#endif
