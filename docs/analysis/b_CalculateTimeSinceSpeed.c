float sub_6ff938(float a0,void *a1)
{
  long v1; // x19 | x20
  float v2; // s0 | s9
  float v3; // s0 | s8
  float v4; // s0 | s9
  
  v1 = ((long *)a1)[7];
  if (!v1)
    sub_11bd7bc();
  v2 = (float)sub_747230(v1,0);
  v1 = ((long *)a1)[7];
  a0 = a0 * dat_129de94;
  if (!v1)
    sub_11bd7bc();
  v3 = (float)sub_747230(v1,0);
  v1 = ((long *)a1)[7];
  if (!v1)
    sub_11bd7bc();
  v4 = (float)sub_747240(v1,0);
  return (v2 + a0) / ((v3 - v4) / (float)sub_112906c(0,0));
}
