#include <dlfcn.h>
#include <stdio.h>
int main(){ void *h=dlopen("/data/data/com.termux/files/home/csr/work/modkit/libmodmenu.so", RTLD_NOW); if(!h){ printf("load fail: %s\n", dlerror()); return 1; } printf("load ok\n"); return 0; }
