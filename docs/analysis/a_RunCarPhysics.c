void sub_748310(struct_2 *a0)
{
  char v1; // w20
  float v2; // ram 0x129d330 | s12
  float v3; // ram 0x129e440 | s11
  long *v4; // ram 0x1877020 | x21
  long v5; // x0
  long v6; // x0
  long v7; // x0 | x20
  long v8; // x20
  long v9; // x0 | x20
  long v10; // x20
  long v11; // x20
  struct_1 *v12; // x20
  long v13; // x20
  unsigned char v14; // w21
  long v15; // x21
  float v16; // s0 | s8
  float v17; // s0 | s8
  unsigned int v18; // s0
  float v19; // s0
  float v20; // s0 | s8
  float v21; // s0 | s9
  float v22; // s0 | s8
  float v23; // s0
  float v24; // s0
  float v25; // s0
  float v26; // s0 | s8
  float v27; // s0
  unsigned int v28; // s0
  float v29; // ram 0x129e434 | s0 | s10
  unsigned long v30; // d0 | d8
  float v31; // s2
  float v32; // s2
  float v33; // s3
  float v34; // s9
  float v35; // s9
  unsigned int v36; // s9
  float v37; // s13
  
  if (!(dat_195ed53 & 1)) {
    sub_11951ec(*dat_1888068);
    dat_195ed53 = 1;
  }
  sub_748780(a0);
  v7 = a0->field_0x48;
  if (!v7)
    sub_11bd7bc();
  if ((0.0f < (float)sub_906ddc(v7,0)) || (a0->field_0x58)) {
    v8 = a0->field_0x40;
    if (!v8)
      sub_11bd7bc();
    if (sub_7f3da8(v8,0) != 1) // branch-flip
      v14 = 0;
    else {
      v9 = a0->field_0x38;
      if (!v9)
        sub_11bd7bc();
      v14 = ~sub_5d3ca8(v9,0) & 1;
    }
    if (!a0)
      sub_11bd7bc();
  }
  else {
    v14 = 0;
  }
  v8 = a0->field_0x40;
  a0->field_0x58 = v14;
  if (!v8)
    sub_11bd7bc();
  v16 = (float)sub_7f3e04(v8,1,0);
  v10 = a0->field_0x78;
  if (!v10)
    sub_11bd7bc();
  v34 = *(float *)(v10 + 0x20);
  v9 = a0->field_0x38;
  if (!v9)
    sub_11bd7bc();
  v17 = (float)sub_5d3cf4(v9,0);
  v11 = a0->field_0x88;
  if (!v11)
    sub_11bd7bc();
  v3 = dat_129e440;
  v29 = dat_129e434;
  v2 = dat_129d330;
  v9 = a0->field_0x38;
  a0->field_0x24 = (v17 / (v16 * v34 * dat_129d330)) * dat_129e440 * *(float *)(v11 + 0x10) * dat_129e434;
  if (!v9)
    sub_11bd7bc();
  sub_5d4344(v9,0);
  v12 = (struct_1 *)a0->field_0x38;
  if (v12) // branch-flip
    v30 = sub_5d3c4c(v12,0);
  else {
    sub_11bd7bc();
    v30 = sub_5d3c4c(0,0);
    sub_11bd7bc();
  }
  v18 = sub_5d4bfc(v30,v12,0);
  v9 = a0->field_0x38;
  a0->field_0xfc = v18;
  if (!v9)
    sub_11bd7bc();
  v19 = (float)sub_5d3c5c(v9,0);
  v8 = a0->field_0x40;
  a0->field_0x71 = 0.0f < v19;
  if (!v8)
    sub_11bd7bc();
  sub_7f4070(v8,0);
  v7 = a0->field_0x48;
  if (!v7)
    sub_11bd7bc();
  sub_906f20(v7,0);
  v13 = a0->field_0x50;
  if (!v13)
    sub_11bd7bc();
  sub_7f5d18(v13,0);
  v9 = a0->field_0x38;
  if (!v9)
    sub_11bd7bc();
  v20 = (float)sub_5d3cf4(v9,0);
  v10 = a0->field_0x78;
  if (!v10)
    sub_11bd7bc();
  v37 = *(float *)(v10 + 0x20);
  v8 = a0->field_0x40;
  if (!v8)
    sub_11bd7bc();
  v21 = (float)sub_7f3dfc(v8,0);
  v11 = a0->field_0x88;
  if (!v11)
    sub_11bd7bc();
  v9 = a0->field_0x38;
  a0->field_0x1c = (v20 / (v37 * v21 * v2)) * v3 * *(float *)(v11 + 0x10);
  if (!v9)
    sub_11bd7bc();
  v22 = (float)sub_5d40dc(v9,0);
  v1 = a0->field_0x70;
  v15 = a0->field_0x90;
  if (!v15)
    sub_11bd7bc();
  v23 = *(float *)(v15 + 0x10);
  if (v1)
    v23 = v23 - a0->field_0x6c;
  v8 = a0->field_0x40;
  if (!v8)
    sub_11bd7bc();
  v24 = (float)sub_7f3fc4(v8,0);
  v4 = dat_1877020;
  v31 = a0->field_0xc8;
  v33 = a0->field_0x120;
  v5 = *dat_1877020;
  v35 = v22 * v23 * v24 * a0->field_0xe4;
  if ((*(unsigned char *)(v5 + 0x10a) & 1) && (!*(int *)(v5 + 0xbc)))
    sub_11a71d4(v5);
  v25 = (float)sub_eb698c(v31 * v33,0,0);
  v32 = *(float *)a0->field_0xc0;
  *(float *)a0->field_0xa8 = v35;
  a0->field_0xac = v35;
  a0->field_0xa4 = v32 * (a0->field_0x118 * v32);
  if (v32 < dat_129d04c)
    a0->field_0xb0 = 0;
  else {
    a0->field_0xb0 = a0->field_0x11c;
  }
  v7 = a0->field_0x48;
  a0->field_0xb4 = v25 * dat_129d078;
  if (!v7)
    sub_11bd7bc();
  v26 = (float)sub_9074ac(v7,0);
  v7 = a0->field_0x48;
  if (!v7)
    sub_11bd7bc();
  v27 = (float)sub_907584(v7,0);
  v6 = *v4;
  v36 = *(unsigned int *)a0->field_0xa8;
  if ((*(unsigned char *)(v6 + 0x10a) & 1) && (!*(int *)(v6 + 0xbc)))
    sub_11a71d4(v6);
  v28 = sub_ec07b8(((union { unsigned int from; float to; }){ .from = v36 }).to,-(v26 * v27),v26 * v27,0,0);
  *(unsigned int *)a0->field_0xa8 = v28;
  a0->field_0xc4 = *(unsigned int *)a0->field_0xc0;
  sub_7489a8(a0);
  sub_748a74(a0);
  sub_7482b0(a0);
  v29 = a0->field_0xc8 * v29;
  if (a0->field_0x20 < v29)
    a0->field_0x20 = v29;
  if (a0->field_0xf0)
    sub_6ff6b8(a0->field_0xf0,0); // tail-call
}
