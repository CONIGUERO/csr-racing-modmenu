void sub_7d8d48(struct_0 *a0)
{
  long *v1; // ram 0x1895f80 | x21
  long *v2; // ram 0x18af978 | x21
  long v3; // x0 | x20
  long v4; // x0 | x20
  long v5; // x0 | x20
  long v6; // x0 | x20
  long v7; // x0 | x20
  unsigned long v8; // x0 | x21
  long v9; // x0 | x21
  long v10; // x0 | x20
  unsigned long v11; // x1
  long v12; // x8
  long v13; // x20
  long v14; // x20
  long v15; // x20
  unsigned long v16; // x20
  long v17; // x20
  long v18; // x20
  unsigned int v19; // s8
  
  if (!(dat_195f25b & 1)) {
    sub_11951ec(*dat_1895900);
    dat_195f25b = 1;
  }
  v2 = dat_18af978;
  v13 = **(long **)(*dat_18af978 + 0xa0);
  if (!v13)
    sub_11bd7bc();
  v3 = sub_848b88(v13,0);
  if (!v3)
    sub_11bd7bc();
  a0->field_0x20 = sub_89d818(v3,0);
  v14 = **(long **)(*v2 + 0xa0);
  if (!v14)
    sub_11bd7bc();
  if (sub_848cb0(v14,0)) {
    v14 = **(long **)(*v2 + 0xa0);
    if (!v14)
      sub_11bd7bc();
    v4 = sub_848cb0(v14,0);
    if (!v4)
      sub_11bd7bc();
    v5 = sub_89d818(v4,0);
    a0->field_0x28 = v5;
    if (!v5)
      sub_11bd7bc();
    a0->field_0x38 = sub_7464e4(v5,0);
  }
  v15 = a0->field_0x20;
  if (!v15)
    sub_11bd7bc();
  a0->field_0x30 = sub_7464e4(v15,0);
  v6 = sub_71ff14(0,0);
  if (!v6)
    sub_11bd7bc();
  v11 = *dat_189fd50;
  a0->field_0x58 = sub_7206c4(v6,v11,0);
  v7 = sub_71ff14(0,0);
  if (!v7)
    sub_11bd7bc();
  v8 = sub_71ff64(v7,0);
  v16 = a0->field_0x58;
  v12 = *dat_1899ba0;
  if ((*(unsigned char *)(v12 + 0x10a) & 1) && (!*(int *)(v12 + 0xbc)))
    sub_11a71d4(v12);
  if (sub_111e820(0,v8,v16,0) & 1) {
    v9 = sub_71ff14(0,0);
    v16 = a0->field_0x58;
    if (!v9)
      sub_11bd7bc();
    sub_720798(v9,v16,0);
  }
  v1 = dat_1895f80;
  v17 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v17)
    sub_11bd7bc();
  if (sub_89c9c4(v17,0)) { // branch-flip
    v18 = **(long **)(*v1 + 0xa0);
    if (!v18)
      sub_11bd7bc();
    v10 = sub_89c9c4(v18,0);
    if (!v10)
      sub_11bd7bc();
    v19 = dat_129e7b8[*(unsigned char *)(v10 + 0x5c)];
    if (!a0)
      sub_11bd7bc();
    a0->field_0x40 = v19;
  }
  else {
    a0->field_0x40 = 0x43c9299a;
  }
  a0->field_0x60 = 0;
  a0->field_0x50 = 0;
  a0->field_0x51 = 0;
  a0->field_0x54 = 0;
}
