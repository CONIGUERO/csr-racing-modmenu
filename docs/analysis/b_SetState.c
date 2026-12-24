void sub_7d5b94(void *a0,unsigned int a1)
{
  long *v1; // x0 | x19
  long *v2; // x8
  
  v1 = (long *)sub_7d87b4(a0,a1);
  v2 = ((long **)a0)[4];
  if (v1 != v2) {
    if (v2)
      (**(void (**)(long *,unsigned long))(*v2 + 0x160))(v2,*(unsigned long *)(*v2 + 0x168));
    ((long **)a0)[4] = v1;
    if (!v1)
      sub_11bd7bc();
    (**(void (**)(long *,unsigned long))(*v1 + 0x150))(v1,*(unsigned long *)(*v1 + 0x158)); // jump-as-call
  }
}
