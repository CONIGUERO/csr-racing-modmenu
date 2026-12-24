void sub_7d87b4(void *a0,unsigned int a1)
{
  struct_0 *v1; // x20
  
  if (!(dat_195f258 & 1)) {
    sub_11951ec(*dat_188c248);
    dat_195f258 = 1;
  }
  v1 = ((struct_0 **)a0)[3];
  if (!v1)
    sub_11bd7bc();
  sub_fd2e6c(v1,a1,(void *)*dat_188e118); // tail-call
}
