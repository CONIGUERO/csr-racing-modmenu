void sub_89e770(struct_0 *a0)
{
  long *v1; // ram 0x185fc38 | x20
  long v2; // x0
  long v3; // x19
  long v4; // x20
  long v5; // x20
  long v6; // x20
  
  if (!(dat_195f8c9 & 1)) {
    sub_11951ec(*dat_18821a8);
    dat_195f8c9 = 1;
  }
  v4 = **(long **)(*dat_1895aa0 + 0xa0);
  if (!v4)
    sub_11bd7bc();
  v5 = *(long *)(v4 + 0x88);
  if (!v5)
    sub_11bd7bc();
  *(char *)(v5 + 0xa1) = 1;
  v6 = a0->field_0x28;
  if (!v6)
    sub_11bd7bc();
  sub_7d5b94(v6,6,0);
  v1 = dat_185fc38;
  v2 = *dat_185fc38;
  if ((*(unsigned char *)(v2 + 0x10a) & 1) && (!*(int *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  if (!**(long **)(v2 + 0xa0))
    v2 = sub_11bd7bc();
  sub_89e870(v2,0);
  v3 = a0->field_0x20;
  if (!v3)
    sub_11bd7bc();
  sub_89e6e8(v3,*dat_1872d90);
  *(char *)(*(long *)(*v1 + 0xa0) + 8) = 0;
}
