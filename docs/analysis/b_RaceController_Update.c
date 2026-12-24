void sub_89dfec(struct_1 *a0)
{
  long v1; // x0
  struct_0 *v2; // x19
  unsigned long v3; // x20
  long v4; // x20
  
  if (!(dat_195f8c5 & 1)) {
    sub_11951ec(*dat_186dfb0);
    dat_195f8c5 = 1;
  }
  v3 = a0->field_0x30;
  v1 = *dat_1899ba0;
  if ((*(unsigned char *)(v1 + 0x10a) & 1) && (!*(int *)(v1 + 0xbc)))
    sub_11a71d4(v1);
  if (sub_111e820(0,v3,0,0) & 1) {
    if (a0->field_0x38) {
      v4 = a0->field_0x30;
      if (!v4)
        sub_11bd7bc();
      sub_5edca8(v4,0);
      a0->field_0x38 = 0;
    }
    v2 = (struct_0 *)a0->field_0x30;
    if (!v2)
      sub_11bd7bc();
    sub_5edcec(v2,0); // tail-call
  }
}
