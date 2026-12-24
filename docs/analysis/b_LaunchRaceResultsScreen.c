void sub_7d735c(void)
{
  long *v1; // ram 0x18635b0 | x21
  long v2; // x0
  long v3; // x0
  unsigned long v4; // x0
  long *v5; // x0 | x19
  unsigned long v6; // x19 | x20
  
  if (!(dat_195f24c & 1)) {
    sub_11951ec(*dat_18b26c8);
    dat_195f24c = 1;
  }
  v1 = dat_18635b0;
  v2 = *dat_18635b0;
  if ((*(unsigned char *)(v2 + 0x10a) & 1) && (!*(int *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  v6 = *(unsigned long *)(*(long *)(v2 + 0xa0) + 8);
  v3 = *dat_1899ba0;
  if ((*(unsigned char *)(v3 + 0x10a) & 1) && (!*(int *)(v3 + 0xbc)))
    sub_11a71d4(v3);
  v4 = sub_111d060(0,v6,0,0);
  v5 = (long *)sub_5b53a8(0,0);
  if (v4 & 1) {
    if (!v5)
      sub_11bd7bc();
    (**(void (**)(long *,unsigned long,unsigned long))(*v5 + 0x1c0))(v5,0x22,*(unsigned long *)(*v5 + 0x1c8)); // jump-as-call
    return;
  }
  v2 = *v1;
  if ((*(unsigned char *)(v2 + 0x10a) & 1) && (!*(int *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  v6 = *(unsigned long *)(*(long *)(v2 + 0xa0) + 8);
  if (!v5)
    sub_11bd7bc();
  (**(void (**)(long *,unsigned long,unsigned long,unsigned long))(*v5 + 0x1e0))(v5,v6,0x22,*(unsigned long *)(*v5 + 0x1e8)); // jump-as-call
}
