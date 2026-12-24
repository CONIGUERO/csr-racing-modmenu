void sub_7f5d18(struct_1 *a0) // return-dupe x4
{
  int v1; // w8
  int v2; // w21
  long v3; // x0 | x20
  long v4; // x0 | x20
  long v5; // x0 | x20
  long v6; // x0 | x20
  long v7; // x0 | x20
  long v8; // x0 | x20
  long v9; // x0 | x20
  long v10; // x0 | x20
  long v11; // x20
  long v12; // x20
  float v13; // s0 | s8
  float v14; // s0
  float v15; // s0 | s8
  float v16; // s0
  float v17; // s0 | s8
  
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  v3 = sub_7470ec(v11,0);
  if (!v3)
    sub_11bd7bc();
  v13 = (float)sub_5d3bfc(v3,0);
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  v14 = (float)sub_747380(v11,0);
  v11 = a0->field_0xa0;
  *(float *)a0->field_0x4c = (v13 - v14) * a0->field_0x90;
  if (!v11)
    sub_11bd7bc();
  v4 = sub_7470f4(v11,0);
  if (!v4)
    sub_11bd7bc();
  v1 = *(int *)(v4 + 0x28);
  v11 = a0->field_0xa0;
  a0->field_0x28 = 10;
  a0->field_0x64 = v1 == 0;
  if (!v11)
    sub_11bd7bc();
  v5 = sub_7470f4(v11,0);
  if (!v5)
    sub_11bd7bc();
  if (*(float *)(v5 + 0x38) < 1.0f) {
    v11 = a0->field_0xa0;
    if (!v11)
      sub_11bd7bc();
    v6 = sub_7470f4(v11,0);
    if (!v6)
      sub_11bd7bc();
    if ((*(int *)(v6 + 0x28)) || (*(float *)(v6 + 0x38) != 0.0f)) {
      *(unsigned int *)a0->field_0x4c = 0xbf800000;
      return;
    }
  }
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  v7 = sub_7470f4(v11,0);
  if (!v7)
    sub_11bd7bc();
  if (!*(int *)(v7 + 0x28)) {
    sub_7f5fe8(a0);
    sub_7f6308(a0);
    sub_7f63b8((struct_0 *)a0); // tail-call
    return;
  }
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  v8 = sub_7470f4(v11,0);
  if (!v8)
    sub_11bd7bc();
  v2 = *(int *)(v8 + 0x28);
  v12 = *(long *)(v8 + 0x40);
  if (!v12)
    sub_11bd7bc();
  if (v2 == *(int *)(v12 + 0x18)) {
    *(unsigned int *)a0->field_0x4c = 0xbf800000;
    a0->field_0x28 = 10;
    return;
  }
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  if (sub_747148(v11,0) & 1) // branch-flip
    sub_7f6500(a0);
  else {
    sub_7f65d8(a0);
  }
  sub_7f6308(a0);
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  v9 = sub_7470ec(v11,0);
  if (!v9)
    sub_11bd7bc();
  v15 = (float)sub_5d3bfc(v9,0);
  v11 = a0->field_0xa0;
  if (!v11)
    sub_11bd7bc();
  v10 = sub_7470ec(v11,0);
  if (!v10)
    sub_11bd7bc();
  if ((float)sub_5d3cf4(v10,0) <= v15)
    a0->field_0x8c = 1;
  else if (!a0->field_0x8c)
    return;
  v17 = a0->field_0x94;
  *(unsigned int *)a0->field_0x4c = 0x3fc00000;
  v16 = (float)sub_1129010(0,0);
  v17 = v17 + v16;
  a0->field_0x94 = v17;
  if (a0->field_0x98 < v17)
    a0->field_0x8d = 1;
}
