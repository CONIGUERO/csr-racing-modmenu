void sub_89e870(unsigned long a0,unsigned char a1)
{
  long *v1; // ram 0x185fc38 | x20
  long v2; // x0
  
  if (!(dat_195f8cc & 1)) {
    sub_11951ec(*dat_187cde8);
    dat_195f8cc = 1;
  }
  v1 = dat_185fc38;
  v2 = *dat_185fc38;
  if ((*(unsigned char *)(v2 + 0x10a) & 1) && (!*(int *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  *(unsigned char *)(*(long *)(v2 + 0xa0) + 8) = a1 & 1;
}
