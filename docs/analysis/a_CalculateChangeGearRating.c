void sub_7f6308(struct_1 *a0) // ternary
{
  unsigned int v1; // w8 | w9
  unsigned long v2; // x8
  float v3; // s0
  float v4; // s2
  
  v3 = a0->field_0x4c;
  a0->field_0x30 = ((unsigned int *)&a0->field_0x28)[1];
  if ((a0->field_0x58 < v3) || (a0->field_0x8d))
    v2 = 0x400000009;
  else {
    if (a0->field_0x54 < v3) {
      a0->field_0x28 = 0x300000007;
      if ((a0->field_0x5c <= v3) && (v3 <= a0->field_0x60))
        *(unsigned int *)&a0->field_0x28 = 8;
      sub_7f6794((struct_0 *)a0); // tail-call, return-dupe
      return;
    }
    v4 = a0->field_0x50;
    if (v4 < v3) {
      v1 = (!((a0->field_0x54 - v4) * dat_129d490 < v3 - v4)) ? 1 : 2;
      *(unsigned int *)&a0->field_0x28 = 6;
      ((unsigned int *)&a0->field_0x28)[1] = v1;
      sub_7f6794((struct_0 *)a0);
      return;
    }
    v2 = 5;
  }
  a0->field_0x28 = v2;
  sub_7f6794((struct_0 *)a0);
  return;
}
