// Function: sub_615b60 @ 0x615b60
int4 sub_615b60(void *a0,int4 a1) // return-dupe
{
  int4 v1; // w22 | w26
  unsigned long *v2; // ram 0x1887680 | x24
  unsigned long *v3; // ram 0x188b4f8 | x25
  int8 *v4; // ram 0x18b2650 | x23
  unsigned long v5; // x0 | x21
  int8 v6; // x0 | x21
  int8 v7; // x0
  int8 v8; // x0
  int8 v9; // x0 | x21
  int8 v10; // x0 | x21
  int8 v11; // x0
  int8 v12; // x0 | x20
  int8 v13; // x0 | x20
  int8 v14; // x0 | x22
  int8 v15; // x0 | x22
  int8 v16; // x0 | x22
  int8 v17; // x0 | x22
  unsigned long v18; // x1
  unsigned long v19; // x2
  int8 v20; // x8
  int4 v21; // w21
  int4 *v22; // x22
  int8 v23; // x22
  int8 v24; // x22
  
  if (!(dat_195e264 & 1)) {
    sub_11951ec(*dat_18af388);
    dat_195e264 = 1;
  }
  v5 = sub_6abe9c(0,0);
  v20 = *dat_1899ba0;
  if ((*(uint1 *)(v20 + 0x10a) & 1) && (!*(int4 *)(v20 + 0xbc)))
    sub_11a71d4(v20);
  if (sub_111d060(0,v5,0,0) & 1)
    return 0;
  v6 = sub_6abe9c(0,0);
  if (!v6)
    sub_11bd7bc(); // no-return
  v7 = sub_6abf78(v6,0);
  v4 = dat_18b2650;
  if (!v7)
    return 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v1 = *(int4 *)(((int8 *)a0)[3] + 0xb8);
  v8 = *dat_18b2650;
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  v9 = sub_7e9e94(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  v10 = sub_7eaa24(v9,0);
  if (!v10)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v10 + 0x18))
    sub_11bd7bc(); // no-return
  if (*(int4 *)(*(int8 *)(v10 + 0x18) + 0x20) <= v1 + a1) {
    v11 = *v4;
    if ((*(uint1 *)(v11 + 0x10a) & 1) && (!*(int4 *)(v11 + 0xbc)))
      sub_11a71d4(v11);
    v12 = sub_7e9e94(0,0);
    if (!v12)
      sub_11bd7bc(); // no-return
    v13 = sub_7eaa24(v12,0);
    if (!v13)
      sub_11bd7bc(); // no-return
    if (!*(int8 *)(v13 + 0x18))
      sub_11bd7bc(); // no-return
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    a1 = *(int4 *)(*(int8 *)(v13 + 0x18) + 0x20) - *(int4 *)(((int8 *)a0)[3] + 0xb8);
  }
  v2 = dat_1887680;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v22 = (int4 *)(((int8 *)a0)[3] + 0xb8);
  *v22 = *v22 + a1;
  v3 = dat_188b4f8;
  v21 = 0;
  while( true ) {
    v11 = *v4;
    if ((*(uint1 *)(v11 + 0x10a) & 1) && (!*(int4 *)(v11 + 0xbc)))
      sub_11a71d4(v11);
    v14 = sub_7e9e94(0,0);
    if (!v14)
      sub_11bd7bc(); // no-return
    v15 = sub_7ea948(v14,0);
    if (!v15)
      sub_11bd7bc(); // no-return
    v23 = *(int8 *)(v15 + 0x70);
    if (!v23)
      sub_11bd7bc(); // no-return
    v18 = *v2;
    if (v21 == sub_10ac300(v23,v18))
      return a1;
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    v11 = *v4;
    v1 = *(int4 *)(((int8 *)a0)[3] + 0xb8);
    if ((*(uint1 *)(v11 + 0x10a) & 1) && (!*(int4 *)(v11 + 0xbc)))
      sub_11a71d4(v11);
    v16 = sub_7e9e94(0,0);
    if (!v16)
      sub_11bd7bc(); // no-return
    v17 = sub_7ea948(v16,0);
    if (!v17)
      sub_11bd7bc(); // no-return
    v24 = *(int8 *)(v17 + 0x70);
    if (!v24) break;
    v19 = *v3;
    if ((int4)sub_10ac308(v24,v21,v19) < v1)
      sub_615e60(a0,v21);
    v21 += 1;
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_616114 @ 0x616114
unsigned long sub_616114(void *a0,int4 a1) // return-dupe x2
{
  unsigned long v1; // x0 | x21
  int8 v2; // x0 | x21
  int8 v3; // x8
  int4 *v4; // x20
  
  if (!(dat_195e266 & 1)) {
    sub_11951ec(*dat_186c3e8);
    dat_195e266 = 1;
  }
  v1 = sub_6abe9c(0,0);
  v3 = *dat_1899ba0;
  if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc)))
    sub_11a71d4(v3);
  if (sub_111d060(0,v1,0,0) & 1)
    return 0;
  v2 = sub_6abe9c(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  if (!sub_6abf78(v2,0))
    return 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  if (*(int4 *)(((int8 *)a0)[3] + 0xb8) - a1 <= -1)
    return 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v4 = (int4 *)(((int8 *)a0)[3] + 0xb8);
  *v4 = *v4 - a1;
  return 1;
}

// Function: sub_616224 @ 0x616224
unsigned int sub_616224(void *a0) // return-dupe
{
  unsigned long v1; // x0 | x20
  int8 v2; // x0 | x20
  int8 v3; // x8
  
  if (!(dat_195e267 & 1)) {
    sub_11951ec(*dat_1885eb0);
    dat_195e267 = 1;
  }
  v1 = sub_6abe9c(0,0);
  v3 = *dat_1899ba0;
  if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc)))
    sub_11a71d4(v3);
  if (sub_111d060(0,v1,0,0) & 1)
    return 0;
  v2 = sub_6abe9c(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  if (!sub_6abf78(v2,0))
    return 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(unsigned int *)(((int8 *)a0)[3] + 0xb8);
}

// Function: sub_617c00 @ 0x617c00
bool sub_617c00(unsigned long a0)
{
  int4 v1; // w0 | w19
  
  v1 = sub_616224((void *)a0);
  if (!sub_80e338(0,0))
    sub_11bd7bc(); // no-return
  return v1 == sub_8286fc();
}

// Function: sub_615f30 @ 0x615f30
void sub_615f30(void *a0) // return-dupe x2
{
  unsigned long v1; // x23
  unsigned long v2; // x22
  int8 *v3; // ram 0x188d680 | x24
  unsigned long v4; // x0 | x20
  int8 v5; // x0 | x20
  int8 v6; // x0
  int8 v7; // x0
  int8 v8; // x0
  int8 v9; // x0
  int8 v10; // x0 | x20
  int8 v11; // x0 | x20
  int8 v12; // x0
  int8 v13; // x8
  int8 v14; // x21 | x22
  unsigned __int128 v15; // x1:x0
  unsigned __int128 v16; // x1:x0
  
  if (!(dat_195e265 & 1)) {
    sub_11951ec(*dat_187b138);
    dat_195e265 = 1;
  }
  v4 = sub_6abe9c(0,0);
  v13 = *dat_1899ba0;
  if ((*(uint1 *)(v13 + 0x10a) & 1) && (!*(int4 *)(v13 + 0xbc)))
    sub_11a71d4(v13);
  if (sub_111d060(0,v4,0,0) & 1)
    return;
  v5 = sub_6abe9c(0,0);
  if (!v5)
    sub_11bd7bc(); // no-return
  v6 = sub_6abf78(v5,0);
  v3 = dat_188d680;
  if (!v6)
    return;
  v7 = *dat_188d680;
  if ((*(uint1 *)(v7 + 0x10a) & 1) && (!*(int4 *)(v7 + 0xbc)))
    sub_11a71d4(v7);
  v15 = sub_aae93c(0,0);
  v14 = ((int8 *)a0)[3];
  if (!v14)
    sub_11bd7bc(); // no-return
  v8 = *dat_1884020;
  v1 = *(unsigned long *)(v14 + 0xc0);
  v2 = *(unsigned long *)(v14 + 200);
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  if (!(sub_e02820(0,SUB168(v15,0),SUB168(v15,8),v1,v2,0) & 1)) {
    v9 = *dat_18b2650;
    if ((*(uint1 *)(v9 + 0x10a) & 1) && (!*(int4 *)(v9 + 0xbc)))
      sub_11a71d4(v9);
    v10 = sub_7e9e94(0,0);
    if (!v10)
      sub_11bd7bc(); // no-return
    v11 = sub_7ea91c(v10,0);
    if (!v11)
      sub_11bd7bc(); // no-return
    if (*(int4 *)(v11 + 0x20))
      return;
  }
  v12 = *v3;
  v14 = ((int8 *)a0)[3];
  if ((*(uint1 *)(v12 + 0x10a) & 1) && (!*(int4 *)(v12 + 0xbc)))
    sub_11a71d4(v12);
  v16 = sub_aae93c(0,0);
  if (!v14)
    sub_11bd7bc(); // no-return
  *(int8 *)(v14 + 0xc0) = SUB168(v16,0);
  *(int8 *)(v14 + 200) = SUB168(v16,8);
}

// Function: sub_6162f4 @ 0x6162f4
undefined16 sub_6162f4(void *a0)
{
  int8 *v1; // ram 0x1884020 | x19
  unsigned long v2; // x0 | x20
  int8 v3; // x0 | x20
  int8 v4; // x0
  unsigned long v5; // x0
  char v6 [16]; // x1:x0
  unsigned long v7; // x1
  int8 v8; // x8
  int8 v9; // x19
  
  if (!(dat_195e268 & 1)) {
    sub_11951ec(*dat_1871e20);
    dat_195e268 = 1;
  }
  v2 = sub_6abe9c(0,0);
  v8 = *dat_1899ba0;
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  if (!(sub_111d060(0,v2,0,0) & 1)) {
    v3 = sub_6abe9c(0,0);
    if (!v3)
      sub_11bd7bc(); // no-return
    if (sub_6abf78(v3,0)) {
      v9 = ((int8 *)a0)[3];
      if (!v9)
        sub_11bd7bc(); // no-return
      v5 = *(unsigned long *)(v9 + 0xc0);
      v7 = *(unsigned long *)(v9 + 200);
      *(unsigned long *)&v6[8] = v7; // return-dupe
      *(unsigned long *)v6 = v5;
      return *(unsigned __int128 *)v6;
    }
  }
  v1 = dat_1884020;
  v4 = *dat_1884020;
  if ((*(uint1 *)(v4 + 0x10a) & 1) && (!*(int4 *)(v4 + 0xbc))) {
    sub_11a71d4(v4);
    v4 = *v1;
  }
  v5 = *(unsigned long *)(*(int8 *)(v4 + 0xa0) + 0x10);
  v7 = *(unsigned long *)(*(int8 *)(v4 + 0xa0) + 0x18);
  *(unsigned long *)&v6[8] = v7;
  *(unsigned long *)v6 = v5;
  return *(unsigned __int128 *)v6;
}

// Function: sub_61ccf4 @ 0x61ccf4
undefined16 sub_61ccf4(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(char (*)[16])(((int8 *)a0)[3] + 0x398);
}

// Function: sub_61cd5c @ 0x61cd5c
undefined16 sub_61cd5c(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(char (*)[16])(((int8 *)a0)[3] + 0x3a8);
}

// Function: sub_61dbd8 @ 0x61dbd8
void sub_61dbd8(void *a0,unsigned int a1)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  *(unsigned int *)(((int8 *)a0)[3] + 0x428) = a1;
}

// Function: sub_61dc04 @ 0x61dc04
unsigned int sub_61dc04(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(unsigned int *)(((int8 *)a0)[3] + 0x428);
}

// Function: sub_620884 @ 0x620884
void sub_620884(void *a0,uint1 a1)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  *(uint1 *)(((int8 *)a0)[3] + 0x548) = a1 & 1;
}

// Function: sub_6208b4 @ 0x6208b4
char sub_6208b4(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(char *)(((int8 *)a0)[3] + 0x548);
}

// Function: sub_6a98e0 @ 0x6a98e0
unsigned long sub_6a98e0(void)
{
  void *v1; // x0 | x19
  
  v1 = (void *)sub_854be4(0,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  return sub_854c88(v1,0); // tail-call
}

// Function: sub_6a95dc @ 0x6a95dc
unsigned int sub_6a95dc(void)
{
  int8 *v1; // ram 0x18aa158 | x20
  int8 v2; // x0 | x19
  int8 v3; // x2
  int8 v4; // x8
  
  if (!(dat_195e7af & 1)) {
    sub_11951ec(*dat_189f3d8);
    dat_195e7af = 1;
  }
  v2 = sub_6a965c();
  v1 = dat_18aa158;
  v4 = *dat_18aa158;
  if ((*(uint1 *)(v4 + 0x10a) & 1) && (!*(int4 *)(v4 + 0xbc))) {
    sub_11a71d4(v4);
    v4 = *v1;
  }
  v3 = *(int8 *)(*(int8 *)(v4 + 0xa0) + 0x10);
  return sub_e219b4(0,v2,v3,0); // tail-call
}

// Function: sub_80e388 @ 0x80e388
unsigned long sub_80e388(void)
{
  void *v1; // x0 | x19
  void *v2; // x0 | x19
  void *v3; // x0 | x19
  
  v1 = (void *)sub_854be4(0,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  if (!sub_854c88(v1,0))
    return 0;
  v2 = (void *)sub_854be4(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  v3 = (void *)sub_854c88(v2,0);
  if (!v3)
    sub_11bd7bc(); // no-return
  return sub_616224(v3,0); // tail-call
}

// Function: sub_80e4d4 @ 0x80e4d4
unsigned int sub_80e4d4(struct_0 *a0,int4 a1,int4 a2,int4 a3)
{
  unsigned int v1; // w0 | w22
  void *v2; // x0 | x22
  int8 v3; // x0 | x22
  void *v4; // x0 | x22
  int8 v5; // x0 | x22
  
  if (0 <= a1) { // branch-flip
    if (!a2) {
      v2 = (void *)sub_854be4(0,0);
      if (!v2)
        sub_11bd7bc(); // no-return
      v3 = sub_854c88(v2,0);
      if (!v3)
        sub_11bd7bc(); // no-return
      sub_615f30((void *)v3,0);
    }
    v4 = (void *)sub_854be4(0,0);
    if (!v4)
      sub_11bd7bc(); // no-return
    v5 = sub_854c88(v4,0);
    if (!v5)
      sub_11bd7bc(); // no-return
    v1 = sub_615b60((void *)v5,a1,0);
    if (!a3)
      a0->field_0x5c = a0->field_0x5c + a1;
    if ((a0->field_0x20) && ((a3 == 1 || (a0->field_0x58))))
      sub_11589dc(a0->field_0x20,0);
    if ((!(sub_828a20() & 1)) && (a0->field_0x30))
      sub_11589dc(a0->field_0x30,0);
  }
  else {
    v1 = 0;
  }
  return v1;
}

// Function: sub_82866c @ 0x82866c
unsigned int sub_82866c(struct_0 *a0,unsigned int a1)
{
  int4 v1; // w0 | w21
  unsigned int v2; // w0
  void *v3; // x0 | x22
  void *v4; // x0 | x22
  
  v1 = sub_8286fc();
  v3 = (void *)sub_854be4(0,0);
  if (!v3)
    sub_11bd7bc(); // no-return
  v4 = (void *)sub_854c88(v3,0);
  if (!v4)
    sub_11bd7bc(); // no-return
  v2 = sub_ceabf4(0,0,v1 - sub_616224(v4,0),0);
  return sub_80e4d4(a0,v2,0,a1); // tail-call
}

// Function: sub_8286fc @ 0x8286fc
uint8 sub_8286fc(void)
{
  void *v1; // x0 | x19
  int8 v2; // x0 | x19
  uint8 v3; // x0
  int8 v4; // x0 | x19
  void *v5; // x0 | x19
  uint8 v6; // x0
  int8 v7; // x0 | x19
  int8 v8; // x0 | x19
  int8 v9; // x8
  
  if (!(dat_195f4db & 1)) {
    sub_11951ec(*dat_18b0c10);
    dat_195f4db = 1;
  }
  v1 = (void *)sub_854be4(0,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  v2 = sub_854c88(v1,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  v3 = sub_6208b4((void *)v2,0);
  v9 = *dat_18b2650;
  if (v3 & 1) {
    if ((*(uint2 *)(v9 + 0x109) & 0x100) && (!*(int4 *)(v9 + 0xbc)))
      sub_11a71d4(v9);
    v4 = sub_7e9e94(0,0);
    if (!v4)
      sub_11bd7bc(); // no-return
    v5 = (void *)sub_7e9dfc(v4,0);
    if (!v5)
      sub_11bd7bc(); // no-return
    v6 = sub_5e86ec(v5,0); // tail-call
    return v6;
  }
  if ((*(uint2 *)(v9 + 0x109) & 0x100) && (!*(int4 *)(v9 + 0xbc)))
    sub_11a71d4(v9);
  v7 = sub_7e9e94(0,0);
  if (!v7)
    sub_11bd7bc(); // no-return
  v8 = sub_7eaa24(v7,0);
  if (!v8)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v8 + 0x18))
    sub_11bd7bc(); // no-return
  return *(uint4 *)(*(int8 *)(v8 + 0x18) + 0x1c);
}

// Function: sub_828840 @ 0x828840
void sub_828840(void *a0)
{
  void *v1; // x0 | x20
  int8 v2; // x0 | x20
  void *v3; // x0 | x20
  void *v4; // x0 | x20
  
  v1 = (void *)sub_854be4(0,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  v2 = sub_854c88(v1,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  sub_615f30((void *)v2,0);
  v3 = (void *)sub_854be4(0,0);
  if (!v3)
    sub_11bd7bc(); // no-return
  v4 = (void *)sub_854c88(v3,0);
  if (!v4)
    sub_11bd7bc(); // no-return
  sub_8288dc(a0,sub_616224(v4,0)); // tail-call
}

// Function: sub_8288dc @ 0x8288dc
uint4 sub_8288dc(void *a0,int4 a1)
{
  uint4 v1; // w0 | w19
  int4 v2; // w0 | w21
  void *v3; // x0 | x19
  int8 v4; // x0 | x19
  void *v5; // x0 | x21
  void *v6; // x0 | x21
  void *v7; // x0 | x20
  int8 v8; // x0 | x20
  
  v3 = (void *)sub_854be4(0,0);
  if (!v3)
    sub_11bd7bc(); // no-return
  v4 = sub_854c88(v3,0);
  if (!v4)
    sub_11bd7bc(); // no-return
  v1 = sub_616114((void *)v4,a1,0);
  if (v1 & 1) {
    sub_6bcf40((float4)a1,0,9,0);
    sub_62b290((float4)a1,0,10,0);
    if (((int8 *)a0)[5])
      sub_11589dc(((int8 *)a0)[5],0);
    v5 = (void *)sub_854be4(0,0);
    if (!v5)
      sub_11bd7bc(); // no-return
    v6 = (void *)sub_854c88(v5,0);
    if (!v6)
      sub_11bd7bc(); // no-return
    v2 = sub_616224(v6,0);
    if (v2 == sub_8286fc() - a1) {
      v7 = (void *)sub_854be4(0,0);
      if (!v7)
        sub_11bd7bc(); // no-return
      v8 = sub_854c88(v7,0);
      if (!v8)
        sub_11bd7bc(); // no-return
      sub_615f30((void *)v8,0);
    }
  }
  return v1 & 1;
}

