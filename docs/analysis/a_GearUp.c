void sub_7f6a68(struct_1 *a0,unsigned long a1)
{
  unsigned int v1; // w8
  
  a0->field_0x8c = 0;
  a0->field_0x8d = 0;
  a0->field_0x94 = 0;
  *(unsigned long *)a0->field_0x2c = 0x500000005;
  if (a0->field_0x10)
    sub_7f6b64(a0->field_0x10,a0->field_0x28,0);
  if (!(a1 & 1))
    a0->field_0x34 = a0->field_0x34 + 1;
  v1 = a0->field_0x28;
  if (v1 <= 9) {
    if (0xb < dat_129e940[(int)v1])
      return;
    switch(v1) {
      case 3:
        a0->field_0x38 = 1;
        break;
      case 5:
        break;
      case 6:
        a0->field_0x40 = a0->field_0x40 + 1;
        break;
      case 7:
        a0->field_0x44 = a0->field_0x44 + 1;
        break;
      case 8:
        a0->field_0x3c = a0->field_0x3c + 1;
        break;
      case 9:
        a0->field_0x48 = a0->field_0x48 + 1;
        break;
      default:
        a0->field_0x38 = 0;
      
    }
  }
  sub_7f6d74(a0);
  sub_7f6f04((struct_0 *)a0); // tail-call
}
