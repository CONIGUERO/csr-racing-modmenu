bool sub_1095270(struct_0 *a0,unsigned int a1,void *a2)
{
  unsigned int v1; // w4
  unsigned long v2; // x8
  int (*v3)(unsigned long,unsigned long,unsigned int,unsigned long,unsigned int); // pc | x9
  
  v1 = a0->field_0x18;
  v2 = a0->field_0x10;
  v3 = (int (*)(unsigned long,unsigned long,unsigned int,unsigned long,unsigned int))**(unsigned long **)(*(long *)(((long *)a2)[3] + 0xa8) + 0xb0);
  return (*v3)(0,v2,a1 & 1,0,v1) != -1;
}
