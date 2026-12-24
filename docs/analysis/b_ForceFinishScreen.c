void sub_5b53f8(long *a0)
{
  long *v1; // ram 0x18635b0 | x20
  long v2; // x0
  
  if (!(dat_195df37 & 1)) {
    sub_11951ec(*dat_1884ed8);
    dat_195df37 = 1;
  }
  v1 = dat_18635b0;
  v2 = *dat_18635b0;
  if ((*(unsigned char *)(v2 + 0x10a) & 1) && (!*(int *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  if (!**(char **)(v2 + 0xa0))
    (**(void (**)(long *,unsigned long,unsigned long))(*a0 + 0x2b0))(a0,1,*(unsigned long *)(*a0 + 0x2b8)); // jump-as-call
}
