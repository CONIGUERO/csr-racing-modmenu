void sub_6ff6b8(struct_0 *a0) // return-dupe x3
{
  int v1; // w20
  unsigned int v2; // w21
  long v3; // x0 | x20
  long v4; // x20
  long v5; // x20 | x21
  float v6; // s0
  float v7; // s0 | s8
  float v8; // s0 | s8
  float v9; // s0
  float v10; // s0
  float v11; // s0
  float v12; // s8 | s9
  
  if (!a0->field_0x24)
    return;
  v12 = a0->field_0x20;
  v6 = (float)sub_112906c(0,0);
  v1 = a0->field_0x28;
  v5 = a0->field_0x10;
  a0->field_0x20 = v12 + v6;
  if (!v5)
    sub_11bd7bc();
  if (v1 < *(int *)(v5 + 0x18)) {
    v3 = a0->field_0x38;
    if (!v3)
      sub_11bd7bc();
    v7 = (float)sub_747250(v3,0);
    v5 = a0->field_0x10;
    v2 = a0->field_0x28;
    if (!v5)
      sub_11bd7bc();
    if (*(unsigned int *)(v5 + 0x18) <= v2)
      sub_11bd6a0(sub_11be3a8(),0);
    if (*(float *)(v5 + (int)v2 * 4L + 0x20) <= v7) {
      v5 = a0->field_0x10;
      v2 = a0->field_0x28;
      if (!v5)
        sub_11bd7bc();
      if (*(unsigned int *)(v5 + 0x18) <= v2)
        sub_11bd6a0(sub_11be3a8(),0);
      v8 = (float)sub_6ff938(((union { unsigned int from; float to; }){ .from = *(unsigned int *)(v5 + (int)v2 * 4L + 0x20) }).to,a0);
      v4 = a0->field_0x18;
      v2 = a0->field_0x28;
      v12 = a0->field_0x20;
      if (!v4)
        sub_11bd7bc();
      if (*(unsigned int *)(v4 + 0x18) <= v2)
        sub_11bd6a0(sub_11be3a8(),0);
      *(float *)(v4 + (int)v2 * 4L + 0x20) = v12 - v8;
      a0->field_0x28 = a0->field_0x28 + 1;
    }
  }
  v3 = a0->field_0x38;
  if (!v3)
    sub_11bd7bc();
  if (dat_129d4e4 < (float)sub_7471f0(v3,0)) {
    v9 = (float)sub_6ff9e4(dat_129d4e4,a0);
    if (a0->field_0x2c == -1.0f) {
      v3 = a0->field_0x38;
      a0->field_0x2c = a0->field_0x20 - v9;
      if (!v3)
        sub_11bd7bc();
      a0->field_0x40 = sub_747250(v3,0);
    }
  }
  v3 = a0->field_0x38;
  if (!v3)
    sub_11bd7bc();
  if (dat_129d958 < (float)sub_7471f0(v3,0)) {
    v10 = (float)sub_6ff9e4(dat_129d958,a0);
    if (a0->field_0x30 == -1.0f) {
      v3 = a0->field_0x38;
      a0->field_0x30 = a0->field_0x20 - v10;
      if (!v3)
        sub_11bd7bc();
      a0->field_0x44 = sub_747250(v3,0);
    }
  }
  v3 = a0->field_0x38;
  if (!v3)
    sub_11bd7bc();
  if (dat_129d884 < (float)sub_7471f0(v3,0)) {
    v11 = (float)sub_6ff9e4(dat_129d884,a0);
    if (a0->field_0x34 == -1.0f) {
      v3 = a0->field_0x38;
      a0->field_0x34 = a0->field_0x20 - v11;
      if (!v3)
        sub_11bd7bc();
      a0->field_0x48 = sub_747250(v3,0);
    }
  }
}
