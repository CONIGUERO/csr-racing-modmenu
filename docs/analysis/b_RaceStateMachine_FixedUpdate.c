void sub_7d8784(void *a0)
{
  long *v1; // x19
  
  v1 = ((long **)a0)[4];
  if (!v1)
    sub_11bd7bc();
  (**(void (**)(long *,unsigned long))(*v1 + 0x170))(v1,*(unsigned long *)(*v1 + 0x178)); // jump-as-call
}
