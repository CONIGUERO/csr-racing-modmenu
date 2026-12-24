long sub_747460(void *a0,unsigned int a1)
{
  unsigned long *v1; // ram 0x1890948 | x23
  unsigned long *v2; // ram 0x1891210 | x24
  unsigned long *v3; // ram 0x1898cd0 | x22
  unsigned long v4; // stack - 0x58
  unsigned int v5; // w0
  long v6; // x0 | x19
  long v7; // x0 | x21
  unsigned long v8; // x1
  long v9; // x21
  unsigned long v10; // stack - 0x50
  unsigned long v11; // stack - 0x48
  
  if (!(dat_195ed4d & 1)) {
    sub_11951ec(*dat_1863890);
    dat_195ed4d = 1;
  }
  v10 = 0;
  v11 = 0;
  v4 = 0;
  v6 = sub_11ca368(*dat_1899bb0);
  sub_1093a7c(v6,*dat_18aaad8);
  v9 = ((long *)a0)[0x26];
  if (!v9)
    sub_11bd7bc();
  sub_10ae6cc(&v4,v9,*dat_1880058);
  v3 = dat_1898cd0;
  v2 = dat_1891210;
  v1 = dat_1890948;
  while (v8 = *v3, sub_bbe650(&v4,v8) & 1) {
    v7 = sub_bbe71c(&v4,*v1);
    if (!v7)
      sub_11bd7bc();
    v5 = sub_7475c8(v7,a1,0);
    if (!v6)
      sub_11bd7bc();
    sub_1094ad4(v6,v5 & 1,*v2);
  }
  sub_bbe638(&v4,*dat_1870f90);
  return v6;
}
