unsigned long sub_7f4118(struct_0 *a0) // return-dupe, ternary
{
  int v1; // w20
  long v2; // x0 | x20
  long v3; // x0 | x19
  unsigned int v4; // w8
  long v5; // x19 | x20
  long v6; // x21
  long v7; // x21
  
  v1 = a0->field_0x28;
  v6 = a0->field_0x18;
  if (!v6)
    sub_11bd7bc();
  v7 = *(long *)(v6 + 0x10);
  if (!v7)
    sub_11bd7bc();
  if ((v1 != *(int *)(v7 + 0x18)) && ((v1 = a0->field_0x28, v1 <= 0 || (*(float *)a0->field_0x38 == 1.0f)))) {
    v6 = a0->field_0x18;
    *(unsigned int *)a0->field_0x38 = 0;
    if (!v6)
      sub_11bd7bc();
    v4 = (v1) ? *(unsigned int *)(v6 + 0x28) : *(unsigned int *)(v6 + 0x2c); // branch-flip
    a0->field_0x34 = v4;
    v5 = a0->field_0x20;
    a0->field_0x2c = a0->field_0x28;
    a0->field_0x28 = a0->field_0x28 + 1;
    if (!v5)
      sub_11bd7bc();
    v2 = sub_7470ec(v5,0);
    if (!v2)
      sub_11bd7bc();
    sub_5d4090(v2,0);
    v5 = a0->field_0x20;
    if (!v5)
      sub_11bd7bc();
    v3 = sub_7470fc(v5,0);
    if (!v3)
      sub_11bd7bc();
    sub_90739c(v3,0);
    return 1;
  }
  return 0;
}
