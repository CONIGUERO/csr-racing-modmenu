void sub_89e8e0(void *a0)
{
  long *v1; // ram 0x18ac1f0 | x19
  long v2; // x0 | x19
  long v3; // x0
  long v4; // x0
  long v5; // x0
  long v6; // x19
  long v7; // x19
  
  if (!(dat_195f8ca & 1)) {
    sub_11951ec(*dat_1870f30);
    dat_195f8ca = 1;
  }
  v6 = ((long *)a0)[5];
  if (!v6)
    sub_11bd7bc();
  sub_7d5b94(v6,7,0);
  v2 = sub_705974(0,0);
  if (!v2)
    sub_11bd7bc();
  sub_7079a4(v2,0,0);
  v1 = dat_18ac1f0;
  v3 = *dat_18ac1f0;
  if ((*(unsigned char *)(v3 + 0x10a) & 1) && (!*(int *)(v3 + 0xbc))) {
    sub_11a71d4(v3);
    v3 = *v1;
  }
  v7 = **(long **)(v3 + 0xa0);
  if (!v7)
    sub_11bd7bc();
  sub_923664(v7,1,0);
  v4 = *dat_187ecd8;
  if ((*(unsigned char *)(v4 + 0x10a) & 1) && (!*(int *)(v4 + 0xbc)))
    sub_11a71d4(v4);
  sub_8ffe3c(0,0);
  sub_11290c8(0,0);
  sub_8ffd60(0,0);
  sub_11291ec(0,0);
  if (!**(long **)(*dat_1883708 + 0xa0))
    sub_11bd7bc();
  sub_89ea40();
  v5 = *dat_1889eb8;
  if ((*(unsigned char *)(v5 + 0x10a) & 1) && (!*(int *)(v5 + 0xbc)))
    sub_11a71d4(v5);
  sub_92d12c(0,0); // tail-call
}
