void sub_7d94e8(void *a0,unsigned long a1,unsigned char a2,int a3)
{
  long *v1; // ram 0x1895f80 | x23
  long v2; // x0 | x22
  long v3; // x22
  long v4; // x22
  
  if (!(dat_195f25d & 1)) {
    sub_11951ec(*dat_186ba30);
    dat_195f25d = 1;
  }
  v1 = dat_1895f80;
  v3 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v3)
    sub_11bd7bc();
  if (sub_89c9c4(v3,0)) {
    v4 = **(long **)(*v1 + 0xa0);
    if (!v4)
      sub_11bd7bc();
    v2 = sub_89c9c4(v4,0);
    if (!v2)
      sub_11bd7bc();
    if ((1 <= a3) && (*(char *)(v2 + 0x5d) != '\0' & (a2 ^ 1))) {
      sub_746dac(0,a3 + -2,0); // tail-call
      return;
    }
  }
  sub_749108(0,((struct_0 **)a0)[5],a2 & 1,&((float *)a0)[0x13],0); // tail-call
}
