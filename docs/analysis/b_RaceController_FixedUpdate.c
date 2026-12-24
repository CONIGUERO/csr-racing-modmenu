void sub_89e0ac(struct_0 *a0)
{
  long *v1; // ram 0x18ae2d8 | x20
  long v2; // x0
  long v3; // x20
  
  if (!(dat_195f8c6 & 1)) {
    sub_11951ec(*dat_18a9fd8);
    dat_195f8c6 = 1;
  }
  v1 = dat_18ae2d8;
  v2 = *dat_18ae2d8;
  if ((*(unsigned char *)(v2 + 0x10a) & 1) && (!*(int *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  if (!**(char **)(v2 + 0xa0)) {
    v3 = a0->field_0x28;
    if (!v3)
      sub_11bd7bc();
    sub_7d8784(v3,0);
  }
  a0->field_0x38 = 1;
}
