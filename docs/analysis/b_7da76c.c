bool sub_7da76c(float a0,unsigned long a1,float *a2,int a3) // early-return
{
  long *v1; // ram 0x1895f80 | x22
  bool v2; // w0
  long v3; // x0
  long v4; // x0 | x21
  long v5; // x0 | x20
  long v6; // x21
  long v7; // x20 | x21
  float v8; // s0
  float v9; // s0
  
  if (!(dat_195f286 & 1)) {
    sub_11951ec(*dat_1870ea8);
    dat_195f286 = 1;
  }
  v1 = dat_1895f80;
  v6 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v6)
    sub_11bd7bc();
  if (sub_89c9c4(v6,0)) { // branch-flip
    v3 = *dat_18a64c0;
    if ((*(unsigned char *)(v3 + 0x10a) & 1) && (!*(int *)(v3 + 0xbc)))
      sub_11a71d4(v3);
    if (!(sub_877a40(0,0) & 1)) {
      v7 = **(long **)(*v1 + 0xa0);
      if (!v7)
        sub_11bd7bc();
      v4 = sub_89c9c4(v7,0);
      if (!v4)
        sub_11bd7bc();
      if (!*(char *)(v4 + 0x74)) goto label_7da894;
    }
    v7 = **(long **)(*v1 + 0xa0);
    if (!v7)
      sub_11bd7bc();
    v5 = sub_89c9c4(v7,0);
    if (!v5)
      sub_11bd7bc();
    v8 = (float)sub_89fc08(v5,0);
    v2 = 0.0f <= v8 + (*a2 - a0);
  }
  else {
label_7da894:
    v2 = a0 <= *a2;
    if (((a3 != 2) && (v9 = a0 - *a2, 0.0f <= v9)) && (v9 < dat_129d0fc)) {
      *a2 = a0;
      return 1;
    }
  }
  return v2;
}
