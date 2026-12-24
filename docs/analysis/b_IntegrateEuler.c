void sub_7489a8(struct_1 *a0)
{
  char v1; // w20
  long v2; // x21
  float v3; // s0
  float v4; // s0 | s8
  float v5; // s0
  float v6; // s0
  float v7; // s1
  float v8; // s2
  float v9; // s8 | s9
  float v10; // s10
  
  v3 = a0->field_0xa4;
  v7 = a0->field_0xa8;
  v8 = a0->field_0xb0;
  v10 = a0->field_0xb4;
  v9 = a0->field_0xc0;
  a0->field_0xcc = *(unsigned int *)a0->field_0xc8;
  v4 = (float)sub_112906c(0,0);
  v1 = a0->field_0x70;
  v2 = a0->field_0x90;
  if (!v2)
    sub_11bd7bc();
  v5 = *(float *)(v2 + 0x10);
  if (v1)
    v5 = v5 - a0->field_0x6c;
  v9 = v9 + ((((v7 - v3) - v8) - v10) * v4) / v5;
  a0->field_0xc0 = v9;
  *(float *)a0->field_0xc8 = v9;
  v6 = (float)sub_112906c(0,0);
  a0->field_0xd8 = v9 * v6 + a0->field_0xd8;
  a0->field_0xbc = a0->field_0xb8;
  a0->field_0xb8 = v9 * v6 + a0->field_0xb8;
  sub_748bf0(a0); // tail-call
}
