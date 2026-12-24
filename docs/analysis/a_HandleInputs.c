void sub_748780(struct_1 *a0)
{
  char v1; // w21
  int v2; // w0 | w19
  long v3; // x0 | x20
  unsigned long v4; // x2
  void *v5; // x20
  long v6; // x19 | x20
  long v7; // x20
  struct_0 *v8; // x20
  unsigned int v9; // s8
  
  if (!(dat_195ed55 & 1)) {
    sub_11951ec(*dat_1856378);
    dat_195ed55 = 1;
  }
  v5 = a0->field_0x38;
  v9 = a0->field_0x28;
  if (!v5)
    sub_11bd7bc();
  sub_5d3bd0(((union { unsigned int from; float to; }){ .from = v9 }).to,v5,0);
  v5 = a0->field_0x38;
  v1 = a0->field_0x2e;
  if (!v5)
    sub_11bd7bc();
  sub_5d3be0(v5,v1 != '\0',0);
  if (a0->field_0x2e)
    a0->field_0x72 = 1;
  if ((a0->field_0x2d) && (a0->field_0xdc)) {
    v6 = a0->field_0x40;
    if (!v6)
      sub_11bd7bc();
    if (sub_7f4220(v6,0) & 1) {
      v5 = a0->field_0x38;
      if (!v5)
        sub_11bd7bc();
      sub_5d3c9c(v5,0,0);
      v7 = a0->field_0x50;
      if (!v7)
        sub_11bd7bc();
      sub_7f7024(v7,0);
    }
  }
  if ((!a0->field_0x2c) || (!a0->field_0xdc))
    return;
  if ((a0->field_0xf0) && (a0->field_0x114)) {
    a0->field_0x114 = 0;
    sub_6ff6a8(a0->field_0xf0,0);
  }
  v7 = a0->field_0x50;
  if (!v7)
    sub_11bd7bc();
  v3 = sub_747460(a0,sub_7f678c(v7,0));
  if (!v3)
    sub_11bd7bc();
  v4 = *dat_189a748;
  if (sub_1095270(v3,0,v4) & 1)
    return;
  v6 = a0->field_0x40;
  if (!v6)
    sub_11bd7bc();
  if (sub_7f4118(v6,0) & 1) {
    v5 = a0->field_0x38;
    if (!v5)
      sub_11bd7bc();
    sub_5d3c9c(v5,0,0);
    v8 = (struct_0 *)a0->field_0x50;
    v6 = a0->field_0x40;
    if (!v6)
      sub_11bd7bc();
    v2 = sub_7f3da8(v6,0);
    if (!v8)
      sub_11bd7bc();
    sub_7f6a68(v8,v2 == 1,0); // tail-call
  }
}
