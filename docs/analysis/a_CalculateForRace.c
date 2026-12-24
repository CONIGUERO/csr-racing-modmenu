void sub_7f65d8(struct_0 *a0)
{
  long v1; // x0 | x20
  long v2; // x20
  float v3; // s0 | s10 | s11 | s2
  float v4; // s0
  float v5; // s0
  float v6; // s0
  float v7; // s0
  float v8; // s0
  float v9; // s0
  float v10; // s0
  float v11; // s0
  float v12; // s1 | s11
  float v13; // s1 | s10 | s9
  float v14; // s10 | s8
  float v15; // s10 | s11
  float v16; // s11
  
  v14 = a0->field_0x7c;
  v3 = a0->field_0x84;
  v12 = a0->field_0x88;
  v2 = a0->field_0xa0;
  if (!v2)
    sub_11bd7bc();
  v1 = sub_7470ec(v2,0);
  if (!v1)
    sub_11bd7bc();
  v4 = (float)sub_5d3cf4(v1,0);
  v13 = a0->field_0x7c;
  v5 = (v14 + v3 * v12) - (v4 + -10.0f);
  if (0.0f < v5) {
    v13 = v13 - v5;
    a0->field_0x7c = v13;
  }
  v6 = a0->field_0x80;
  v3 = a0->field_0x84;
  v2 = a0->field_0xa0;
  if (!v2)
    sub_11bd7bc();
  v7 = (float)sub_747380(v2,0);
  v14 = a0->field_0x7c;
  v15 = a0->field_0x84;
  v2 = a0->field_0xa0;
  a0->field_0x50 = (((v13 + v3 * -0.5f) - v6) - v7) * a0->field_0x90;
  if (!v2)
    sub_11bd7bc();
  v8 = (float)sub_747380(v2,0);
  v13 = a0->field_0x7c;
  v3 = a0->field_0x84;
  v12 = a0->field_0x88;
  v2 = a0->field_0xa0;
  a0->field_0x54 = ((v14 + v15 * -0.5f) - v8) * a0->field_0x90;
  if (!v2)
    sub_11bd7bc();
  v9 = (float)sub_747380(v2,0);
  v14 = a0->field_0x7c;
  v15 = a0->field_0x84;
  v16 = a0->field_0x88;
  v2 = a0->field_0xa0;
  a0->field_0x5c = ((v13 + v3 * v12 * -0.5f) - v9) * a0->field_0x90;
  if (!v2)
    sub_11bd7bc();
  v10 = (float)sub_747380(v2,0);
  v13 = a0->field_0x7c;
  v3 = a0->field_0x84;
  v2 = a0->field_0xa0;
  a0->field_0x60 = ((v14 + v15 * v16 * 0.5f) - v10) * a0->field_0x90;
  if (!v2)
    sub_11bd7bc();
  v11 = (float)sub_747380(v2,0);
  a0->field_0x58 = ((v13 + v3 * 0.5f) - v11) * a0->field_0x90;
}
