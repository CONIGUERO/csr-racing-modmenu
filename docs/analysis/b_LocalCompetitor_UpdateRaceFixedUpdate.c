void sub_76195c(void *a0)
{
  char v1; // w8
  long *v2; // ram 0x185fc38 | x20
  unsigned char v3; // w0
  long v4; // x0
  long v5; // x0 | x20
  long v6; // x0 | x22
  long v7; // x0 | x22
  long v8; // x0 | x22
  long v9; // x0 | x22
  long v10; // x0 | x21
  long v11; // x0 | x21
  long v12; // x0 | x21
  long v13; // x0 | x20
  long v14; // x0 | x21
  long v15; // x0 | x20
  long v16; // x0 | x21
  unsigned long v17; // x0 | x21
  unsigned char v18; // stack - 0x34 | w8
  unsigned char v19; // stack - 0x33 | w8
  long v20; // x20
  long v21; // x19 | x20
  long v22; // x21
  long v23; // x21
  long v24; // x21
  unsigned int v25; // s0 | stack - 0x38
  long v26; // stack - 0x38
  
  if (!(dat_195ee14 & 1)) {
    sub_11951ec(*dat_1897080);
    dat_195ee14 = 1;
  }
  v2 = dat_185fc38;
  v4 = *dat_185fc38;
  if ((*(unsigned char *)(v4 + 0x10a) & 1) && (!*(int *)(v4 + 0xbc))) {
    sub_11a71d4(v4);
    v4 = *v2;
  }
  v20 = **(long **)(v4 + 0xa0);
  if (!v20)
    sub_11bd7bc();
  v5 = sub_89dbbc(v20,0);
  v22 = **(long **)(*dat_1895aa0 + 0xa0);
  if (!v22)
    sub_11bd7bc();
  v23 = *(long *)(v22 + 0x88);
  if (!v23)
    sub_11bd7bc();
  v24 = *(long *)(v23 + 0x90);
  if (!v5)
    sub_11bd7bc();
  v6 = sub_5eb108(v5,0);
  if (!v6)
    sub_11bd7bc();
  if (*(char *)(v6 + 0x10)) {
    if (!v24)
      sub_11bd7bc();
    if (sub_723e4c(v24,0) & 1) {
      v18 = sub_7617a0(a0) & 1;
      goto label_761a60;
    }
  }
  v18 = 0;
label_761a60:
  v26 = (unsigned long)v18 << 0x20;
  v7 = sub_89d818(a0,0);
  if (!v7)
    sub_11bd7bc();
  v8 = sub_7470f4(v7,0);
  if (!v8)
    sub_11bd7bc();
  if ((!sub_7f3da8(v8,0)) && (sub_7617a0(a0) & 1))
    v26 = 0x100000000;
  if (!v5)
    sub_11bd7bc();
  v9 = sub_5eb108(v5,0);
  if (!v9)
    sub_11bd7bc();
  if (*(char *)(v9 + 0x11)) { // branch-flip
    if (!v24)
      sub_11bd7bc();
    v19 = sub_723e98(v24,0) & 1;
  }
  else {
    v19 = 0;
  }
  v26._0_6_ = CONCAT15(v19,(undefined5)v26);
  if (!v5)
    sub_11bd7bc();
  v10 = sub_5eb108(v5,0);
  if (!v10)
    sub_11bd7bc();
  v1 = *(char *)(v10 + 0x14);
  v3 = sub_7617a0(a0);
  v11 = sub_89d818(a0,0);
  if (!v11)
    sub_11bd7bc();
  v12 = sub_7470f4(v11,0);
  if (!v12)
    sub_11bd7bc();
  if (1 <= (int)sub_7f3da8(v12,0)) // branch-flip
    v25 = 0x3f800000;
  else {
    if (!v5)
      sub_11bd7bc();
    v13 = sub_5eb108(v5,0);
    if (!v13)
      sub_11bd7bc();
    v25 = 0x3f800000;
    if (!*(char *)(v13 + 0x12))
      v25 = 0;
  }
  v14 = sub_89d818(a0,0);
  if (!v14)
    sub_11bd7bc();
  sub_7470c8(v14,(unsigned long)CONCAT34((undefined3)(CONCAT16(v1 != '\0' & v3,(undefined6)v26) >> 0x20),v25),0);
  v15 = sub_89d818(a0,0);
  if (!v15)
    sub_11bd7bc();
  sub_748310(v15,0);
  v21 = ((long *)a0)[10];
  v16 = sub_89d818(a0,0);
  if (!v16)
    sub_11bd7bc();
  v17 = sub_7470d0(v16,0);
  if (!v21)
    sub_11bd7bc();
  sub_77e1a4(v21,v17,0);
  v21 = ((long *)a0)[10];
  if (!v21)
    sub_11bd7bc();
  sub_77dadc(v21,0);
}
