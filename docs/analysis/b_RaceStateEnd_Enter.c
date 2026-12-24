void sub_7d5f20(struct_0 *a0) // ternary
{
  long v1; // x0 | x20
  long v2; // x0 | x20
  long v3; // x0 | x20
  long v4; // x0
  long v5; // x0
  long v6; // x0 | x20
  long v7; // x0
  long v8; // x0 | x19
  unsigned long v9; // x1
  unsigned int v10; // w20 | w8
  long v11; // x8
  
  if (!(dat_195f249 & 1)) {
    sub_11951ec(*dat_1854c90);
    dat_195f249 = 1;
  }
  v1 = sub_ebbb48(0,*dat_187ae60,0);
  v11 = *dat_1899ba0;
  if ((*(unsigned char *)(v11 + 0x10a) & 1) && (!*(int *)(v11 + 0xbc)))
    sub_11a71d4(v11);
  if (sub_111e820(0,v1,0,0) & 1) {
    if (!v1)
      sub_11bd7bc();
    v9 = *dat_1863c60;
    a0->field_0x20 = sub_ae3c80(v1,v9);
  }
  a0->field_0x28 = 0;
  a0->field_0x2c = 1;
  a0->field_0x2e = 0;
  v2 = sub_787524(0,0);
  if (!v2)
    sub_11bd7bc();
  if (sub_7878a0(v2,0) & 1) {
    v3 = sub_787524(0,0);
    if (!v3)
      sub_11bd7bc();
    sub_787894(v3,0);
  }
  v4 = *dat_1864288;
  if ((*(unsigned char *)(v4 + 0x10a) & 1) && (!*(int *)(v4 + 0xbc)))
    sub_11a71d4(v4);
  sub_89853c(0x3f800000,0,0);
  v5 = *dat_186a7a0;
  if ((*(unsigned char *)(v5 + 0x10a) & 1) && (!*(int *)(v5 + 0xbc)))
    sub_11a71d4(v5);
  v6 = sub_8b5b74(0,0);
  if (!v6)
    sub_11bd7bc();
  v10 = (!*(char *)(v6 + 0x10)) ? 10 : 9;
  if (!a0)
    sub_11bd7bc();
  a0->field_0x30 = v10;
  v7 = *dat_185d530;
  if ((*(unsigned char *)(v7 + 0x10a) & 1) && (!*(int *)(v7 + 0xbc)))
    sub_11a71d4(v7);
  v8 = sub_69c408(0,0);
  if (!v8)
    sub_11bd7bc();
  *(char *)(v8 + 0x18) = 1;
}
