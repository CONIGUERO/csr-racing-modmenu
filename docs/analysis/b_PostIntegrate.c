void sub_748bf0(float a0,struct_0 *a1) // return-dupe
{
  long v1; // x0 | x20
  long v2; // x0 | x20
  long v3; // x20
  long v4; // x20
  long v5; // x20
  float v6; // s0 | s8
  unsigned int v7; // s8
  unsigned int v8; // s9
  float v9; // s9
  unsigned int v10; // s10
  
  v3 = a1->field_0x48;
  if (!v3)
    sub_11bd7bc();
  if (0.0f < (float)sub_906ddc(v3,0)) {
    v4 = a1->field_0x38;
    if (!v4)
      sub_11bd7bc();
    if (!(sub_5d3ca8(v4,0) & 1))
      a1->field_0xec = a1->field_0xec + a0;
  }
  if (!a1->field_0xf8) {
    v1 = sub_eb6c48(a1,0);
    if (!v1)
      sub_11bd7bc();
    v2 = sub_ebb7d8(v1,0);
    v7 = *(unsigned int *)a1->field_0xd0;
    v8 = a1->field_0xd4;
    v10 = a1->field_0xd8;
    if (!v2)
      sub_11bd7bc();
    sub_1129cc0(((union { unsigned int from; float to; }){ .from = v7 }).to,((union { unsigned int from; float to; }){ .from = v8 }).to,((union { unsigned int from; float to; }){ .from = v10 }).to,v2,0);
  }
  if (a1->field_0x108) {
    v9 = a1->field_0x110;
    v6 = (float)sub_eb0b8c(a1->field_0xb8 / dat_129d4e4,a1->field_0x108,0);
    v5 = a1->field_0x100;
    if (!v5)
      sub_11bd7bc();
    *(float *)a1->field_0xd0 = v9 + v6 * *(float *)(v5 + 0x20);
  }
}
