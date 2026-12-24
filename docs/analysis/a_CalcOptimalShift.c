void sub_7f6f04(struct_0 *a0) // return-dupe
{
  unsigned int v1; // w21
  float v2; // ram 0x129e4f0 | s9
  long v3; // x0 | x20
  long v4; // x0 | x20
  long v5; // x0 | x20
  long v6; // x20
  long v7; // x20
  long v8; // x20
  float v9; // s0 | s8
  float v10; // s8
  
  v6 = a0->field_0xa0;
  if (!v6)
    sub_11bd7bc();
  v3 = sub_7470f4(v6,0);
  if (!v3)
    sub_11bd7bc();
  v1 = *(int *)(v3 + 0x28) - 1;
  if (*(int *)(v3 + 0x28) <= 0)
    return;
  v6 = a0->field_0xa0;
  if (!v6)
    sub_11bd7bc();
  v4 = sub_7470f4(v6,0);
  if (!v4)
    sub_11bd7bc();
  v7 = *(long *)(v4 + 0x40);
  if (!v7)
    sub_11bd7bc();
  if (*(unsigned int *)(v7 + 0x18) <= v1)
    sub_11bd6a0(sub_11be3a8(),0);
  v2 = dat_129e4f0;
  v10 = *(float *)(v7 + (int)v1 * 4L + 0x20);
  v6 = a0->field_0xa0;
  if (!v6)
    sub_11bd7bc();
  v8 = *(long *)(v6 + 0x88);
  if (!v8)
    sub_11bd7bc();
  v9 = (float)sub_5fe6fc(*(float *)(v8 + 0x10),v10 * v2,0,0);
  v6 = a0->field_0xa0;
  if (!v6)
    sub_11bd7bc();
  v5 = sub_7470f4(v6,0);
  if (!v5)
    sub_11bd7bc();
  a0->field_0x7c = v9 * (float)sub_7f3eb0(v5);
}
