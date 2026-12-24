unsigned long sub_5b4f4c(void)
{
  long *v1; // ram 0x186e390 | x19
  long *v2; // ram 0x18a64c0 | x19
  long v3; // x0
  unsigned long v4; // x0
  long v5; // x0
  unsigned long v6; // x0
  long v7; // x0
  long v8; // x19
  
  if (!(dat_195df33 & 1)) {
    sub_11951ec(*dat_1876440);
    dat_195df33 = 1;
  }
  v2 = dat_18a64c0;
  v3 = *dat_18a64c0;
  if ((*(unsigned char *)(v3 + 0x10a) & 1) && (!*(int *)(v3 + 0xbc)))
    sub_11a71d4(v3);
  v4 = sub_877a40(0,0);
  v1 = dat_186e390;
  if (v4 & 1) {
    v5 = *v2;
    if ((*(unsigned char *)(v5 + 0x10a) & 1) && (!*(int *)(v5 + 0xbc)))
      sub_11a71d4(v5);
    v6 = sub_876100(0,0); // tail-call
    return v6;
  }
  v7 = *dat_186e390;
  if ((*(unsigned char *)(v7 + 0x10a) & 1) && (!*(int *)(v7 + 0xbc))) {
    sub_11a71d4(v7);
    v7 = *v1;
  }
  v8 = **(long **)(v7 + 0xa0);
  if (!v8)
    sub_11bd7bc();
  return *(unsigned char *)(v8 + 0x10);
}
