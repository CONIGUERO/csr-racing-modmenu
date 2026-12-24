void sub_7d5638(struct_0 *a0,void *a1,unsigned int a2)
{
  sub_ce1f90(a0,0);
  a0->field_0x18 = a1;
  a0->field_0x10 = a2;
  if (!a1)
    sub_11bd7bc();
  sub_7d5684(a1,a0); // tail-call
}
