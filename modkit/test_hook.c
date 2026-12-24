#include <stdio.h>
#include <stdint.h>
#include <dlfcn.h>
#include "hook.h"

static int (*orig_add3)(int,int,int);
static int my_add3(int a, int b, int c) {
    return orig_add3(a, b, c) * 10;
}
static long (*orig_muladd)(long,long);
static long my_muladd(long a, long b) {
    return orig_muladd(a, b) + 1000;
}
int main(int argc, char **argv) {
    void *lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) { printf("dlopen fail %s\n", dlerror()); return 1; }
    int (*f1)(int,int,int) = dlsym(lib, "add3");
    long (*f2)(long,long) = dlsym(lib, "muladd");
    printf("before: add3=%d muladd=%ld\n", f1(1,2,3), f2(4,5));
    ModHook h1, h2;
    int r1 = mod_hook_install(&h1, (uintptr_t)f1, (void*)my_add3);
    int r2 = mod_hook_install(&h2, (uintptr_t)f2, (void*)my_muladd);
    printf("install r1=%d r2=%d\n", r1, r2);
    orig_add3 = (int(*)(int,int,int))h1.tramp;
    orig_muladd = (long(*)(long,long))h2.tramp;
    printf("after: add3=%d muladd=%ld\n", f1(1,2,3), f2(4,5));
    printf("direct hook: add3=%d muladd=%ld\n", my_add3(1,2,3), my_muladd(4,5));
    return 0;
}
