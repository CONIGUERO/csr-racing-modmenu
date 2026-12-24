float sub_6ff9e4(float a0,void *a1)
{
  long v1; // x19 | x20
  float v2; // s0
  
  v1 = ((long *)a1)[7];
  if (!v1)
    sub_11bd7bc();
  v2 = (float)sub_7471f0(v1,0);
  v1 = ((long *)a1)[7];
  if (!v1)
    sub_11bd7bc();
  return (v2 - a0) / (float)sub_747230(v1,0);
}
