void sub_7f6d74(struct_0 *a0)
{
  int v1; // w8
  unsigned int v2; // w8
  long *v3; // ram 0x18af978 | x20
  unsigned int v4; // w0
  long v5; // x0
  long v6; // x0 | x21
  unsigned long v7; // x0 | x21
  long v8; // x8
  unsigned long *v9; // ram 0x1873f60 | ram 0x18988e0 | ram 0x18a5180 | x8
  long v10; // x20
  unsigned long v11; // x20
  long v12; // x21
  
  if (!(dat_195f350 & 1)) {
    sub_11951ec(*dat_18a5698);
    dat_195f350 = 1;
  }
  v10 = a0->field_0xa0;
  if (!v10)
    sub_11bd7bc();
  v4 = sub_7473cc(v10,0);
  v3 = dat_18af978;
  if (((v4 & 1) || (v5 = **(long **)(*dat_18af978 + 0xa0), !v5)) || (!sub_848b88(v5,0)))
    return;
  v11 = a0->field_0xa0;
  v12 = **(long **)(*v3 + 0xa0);
  if (!v12)
    sub_11bd7bc();
  v6 = sub_848b88(v12,0);
  if (!v6)
    sub_11bd7bc();
  v7 = sub_89d818(v6,0);
  v8 = *dat_1899ba0;
  if ((*(unsigned char *)(v8 + 0x10a) & 1) && (!*(int *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  if ((!(sub_111e820(0,v11,v7,0) & 1)) && (v2 = a0->field_0x28 - 1, v2 <= 8)) {
    v1 = dat_129e970[(int)v2];
    if (v1 != 9) { // branch-flip
      if (v1 != 0xc) { // branch-flip
        if (v1 != 10)
          return;
        v9 = dat_18a5180;
      }
      else {
        v9 = dat_18988e0;
      }
    }
    else {
      v9 = dat_1873f60;
    }
    sub_7a8a68(0,*v9,0,0); // tail-call
  }
}
