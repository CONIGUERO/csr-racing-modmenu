void sub_7d8604(void *a0,unsigned long a1)
{
  unsigned long v1; // x0 | x20
  struct_0 *v2; // x0 | x20
  unsigned long v3; // x0
  unsigned long v4; // x0
  unsigned long v5; // x0
  unsigned long v6; // x0
  unsigned long v7; // x0
  unsigned long v8; // x0
  
  if (!(dat_195f256 & 1)) {
    sub_11951ec(*dat_18b25a8);
    dat_195f256 = 1;
  }
  ((unsigned long *)a0)[2] = a1;
  v1 = sub_11ca368(*dat_187bcb8);
  sub_fd1d4c(v1,*dat_187ec90);
  ((unsigned long *)a0)[3] = v1;
  v2 = (struct_0 *)sub_11ca368(*dat_1869fd0);
  v2->field_0x70 = 0xffffffff;
  sub_7d5638(v2,a0,1);
  v3 = *dat_186e758;
  sub_7d5638(sub_11ca368(v3),a0,2);
  v4 = *dat_188e598;
  sub_7d5638(sub_11ca368(v4),a0,3);
  v5 = *dat_1864f08;
  sub_7d5638(sub_11ca368(v5),a0,4);
  v6 = *dat_188e058;
  sub_7d5638(sub_11ca368(v6),a0,5);
  v7 = *dat_18775c0;
  sub_7d5638(sub_11ca368(v7),a0,6);
  v8 = *dat_18a2608;
  sub_7d5638(sub_11ca368(v8),a0,7);
  ((struct_0 **)a0)[4] = v2;
  if (!v2)
    sub_11bd7bc();
  (**(void (**)(struct_0 *,unsigned long))(v2->field_0x0 + 0x150))(v2,*(unsigned long *)(v2->field_0x0 + 0x158)); // jump-as-call
}
