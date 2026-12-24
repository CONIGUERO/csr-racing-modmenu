// Function: sub_5b6440 @ 0x5b6440
unsigned int sub_5b6440(void *a0)
{
  return ((unsigned int *)a0)[0xb];
}

// Function: sub_5b6448 @ 0x5b6448
void sub_5b6448(void *a0,unsigned int a1)
{
  ((unsigned int *)a0)[0xb] = a1;
}

// Function: sub_5d3d14 @ 0x5d3d14
char sub_5d3d14(void *a0)
{
  return ((char *)a0)[0x80];
}

// Function: sub_5d3d1c @ 0x5d3d1c
void sub_5d3d1c(void *a0,uint1 a1)
{
  ((uint1 *)a0)[0x80] = a1 & 1;
}

// Function: sub_5d3d28 @ 0x5d3d28
float4 sub_5d3d28(void *a0)
{
  return ((float4 *)a0)[0x21];
}

// Function: sub_5d3d30 @ 0x5d3d30
void sub_5d3d30(float4 a0,void *a1)
{
  ((float4 *)a1)[0x21] = a0;
}

// Function: sub_5d3f48 @ 0x5d3f48
void sub_5d3f48(struct_0 *a0) // return-dupe
{
  int8 v1; // x20
  
  if (!a0->field_0x80)
    return;
  if (!a0->field_0x20)
    sub_11bd7bc(); // no-return
  v1 = *(int8 *)(a0->field_0x20 + 0x98);
  if (!v1)
    sub_11bd7bc(); // no-return
  *(float4 *)a0->field_0x4c = *(float4 *)(v1 + 0x1c) * a0->field_0x84;
  if (a0->field_0x20) {
    v1 = *(int8 *)(a0->field_0x20 + 0x98);
    if (v1) {
      a0->field_0x58 = *(float4 *)(v1 + 0x20) * a0->field_0x84;
      a0->field_0x54 = *(unsigned int *)a0->field_0x4c;
      return;
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_749f88 @ 0x749f88
void sub_749f88(unsigned long a0,void *a1)
{
  void *v1; // x19
  int8 v2; // x20
  
  if (((union { unsigned int from; float to; }){ .from = (uint4)(uint8)a0 }).to == 0.0f)
    return;
  if (!((int8 *)a1)[2])
    sub_11bd7bc(); // no-return
  v2 = *(int8 *)(((int8 *)a1)[2] + 0x38);
  if (!v2)
    sub_11bd7bc(); // no-return
  sub_5d3d1c((void *)v2,1,0);
  if (((int8 *)a1)[2]) {
    v2 = *(int8 *)(((int8 *)a1)[2] + 0x38);
    if (!v2)
      sub_11bd7bc(); // no-return
    sub_5d3d30(a0,(void *)v2,0);
    if (((int8 *)a1)[2]) {
      v1 = *(void **)(((int8 *)a1)[2] + 0x48);
      if (!v1)
        sub_11bd7bc(); // no-return
      sub_906dec(v1,1,0); // tail-call
      return;
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_72cddc @ 0x72cddc
void sub_72cddc(int8 *a0)
{
  int8 v1; // x0
  
  v1 = a0[0x2c];
  if (v1) {
    sub_72a9f0(a0,(struct_1 *)sub_63b5e8(v1,0)); // tail-call
    return;
  }
  sub_72ce20(a0); // tail-call
}

// Function: sub_72cb40 @ 0x72cb40
void sub_72cb40(void)
{
  int8 *v1; // ram 0x1884c00 | x19
  int8 v2; // x0
  
  if (!(dat_195ec61 & 1)) {
    sub_11951ec(*dat_188ae60);
    dat_195ec61 = 1;
  }
  v1 = dat_1884c00;
  v2 = *dat_1884c00;
  if ((*(uint1 *)(v2 + 0x10a) & 1) && (!*(int4 *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  **(char **)(v2 + 0xa0) = 1;
}

// Function: sub_aae2c8 @ 0xaae2c8
void sub_aae2c8(unsigned long a0,int8 *a1)
{
  unsigned long *v1; // x0
  int8 v2; // x8
  uint4 *v3; // x10
  uint8 v4; // x11
  
  if (!(dat_19608ef & 1)) {
    sub_11951ec(*dat_188bd08);
    dat_19608ef = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v2 = *a1;
  if (*(uint2 *)(v2 + 0x102)) {
    v4 = 0;
    v3 = (uint4 *)(*(int8 *)(v2 + 0x98) + 8);
    do {
      if (*(int8 *)&v3[-2] == *dat_189f788) {
        v1 = (unsigned long *)(v2 + *v3 * 0x10UL + 0x110);
        (*(code *)*v1)(a1,v1[1]); // return-dupe, jump-as-call
        return;
      }
      v4 += 1;
      v3 = &v3[4];
    } while (v4 < *(uint2 *)(v2 + 0x102));
  }
  v1 = (unsigned long *)sub_118e4b4(a1,*dat_189f788,0);
  (*(code *)*v1)(a1,v1[1]);
  return;
}

// Function: sub_7ebd1c @ 0x7ebd1c
char sub_7ebd1c(void *a0)
{
  return ((char *)a0)[0x10];
}

// Function: sub_7ebd24 @ 0x7ebd24
void sub_7ebd24(void *a0,uint1 a1)
{
  ((uint1 *)a0)[0x10] = a1 & 1;
}

// Function: sub_611204 @ 0x611204
void sub_611204(void *a0,unsigned int a1)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  *(unsigned int *)(((int8 *)a0)[3] + 0xf4) = a1;
}

// Function: sub_611230 @ 0x611230
unsigned int sub_611230(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(unsigned int *)(((int8 *)a0)[3] + 0xf4);
}

// Function: sub_611fa4 @ 0x611fa4
void sub_611fa4(void *a0)
{
  unsigned long v1; // x0
  
  v1 = sub_60cf78(a0);
  ((unsigned long *)a0)[7] = sub_618124(v1);
}

// Function: sub_61bbd4 @ 0x61bbd4
unsigned int sub_61bbd4(void *a0,unsigned int a1)
{
  int8 v1; // x0 | x19
  int8 v2; // x20
  
  if (!(dat_195e2a7 & 1)) {
    sub_11951ec(*dat_1857120);
    dat_195e2a7 = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v2 = *(int8 *)(((int8 *)a0)[3] + 0x390);
  if (!v2)
    sub_11bd7bc(); // no-return
  v1 = sub_fbbd68(v2,a1,*dat_1857ef8);
  if (!v1)
    sub_11bd7bc(); // no-return
  return *(unsigned int *)(v1 + 0x30);
}

// Function: sub_61bd78 @ 0x61bd78
unsigned long sub_61bd78(unsigned long a0,unsigned int a1)
{
  unsigned long v1; // x3
  unsigned long v2; // x4
  int8 *v3; // ram 0x1884020 | x25
  int8 *v4; // ram 0x1886c90 | x26
  int8 *v5; // ram 0x18aa158 | x21
  int8 v6; // x0
  int8 v7; // x0
  int8 v8; // x0
  int8 v9; // x0 | x25
  uint8 v10; // x0
  int8 v11; // x0
  int8 v12; // x0
  int8 v13; // x0 | x21
  unsigned long v14; // x0
  unsigned long v15; // x21
  unsigned long v16; // x0 | x19 | x21
  unsigned long v17; // x1 | x20 | x22
  unsigned long v18; // x0 | x23
  unsigned long v19; // x1 | x24
  unsigned __int128 v20; // x1:x0
  unsigned __int128 v21; // x1:x0
  unsigned __int128 v22; // x1:x0
  unsigned __int128 v23; // x1:x0
  
  if (!(dat_195e2a4 & 1)) {
    sub_11951ec(*dat_1890008);
    dat_195e2a4 = 1;
  }
  v5 = dat_18aa158;
  v6 = *dat_18aa158;
  if ((*(uint1 *)(v6 + 0x10a) & 1) && (!*(int4 *)(v6 + 0xbc))) {
    sub_11a71d4(v6);
    v6 = *v5;
  }
  v15 = *(unsigned long *)(*(int8 *)(v6 + 0xa0) + 0x10);
  if (!(sub_61b774(a0,a1) & 1))
    return v15;
  v20 = sub_61c2b8((void *)a0,a1);
  v21 = sub_61bc60(a0,a1);
  v7 = *dat_188d680;
  if ((*(uint1 *)(v7 + 0x10a) & 1) && (!*(int4 *)(v7 + 0xbc)))
    sub_11a71d4(v7);
  v22 = sub_aae93c(0,0);
  v4 = dat_1886c90;
  v19 = SUB168(v22,8);
  v18 = SUB168(v22,0);
  v8 = *dat_1886c90;
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  v9 = sub_722e14(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  v10 = sub_722abc(v9,0);
  v3 = dat_1884020;
  v16 = SUB168(v20,0);
  v17 = SUB168(v20,8);
  if (v10 & 1) {
    v11 = *dat_1884020;
    if ((*(uint1 *)(v11 + 0x10a) & 1) && (!*(int4 *)(v11 + 0xbc))) {
      sub_11a71d4(v11);
      v11 = *v3;
    }
    v1 = *(unsigned long *)(*(int8 *)(v11 + 0xa0) + 0x10);
    v2 = *(unsigned long *)(*(int8 *)(v11 + 0xa0) + 0x18);
    if (sub_e01620(0,SUB168(v21,0),SUB168(v21,8),v1,v2,0) & 1) {
      v12 = *v4;
      if ((*(uint1 *)(v12 + 0x10a) & 1) && (!*(int4 *)(v12 + 0xbc)))
        sub_11a71d4(v12);
      v13 = sub_722e14(0,0);
      if (!v13)
        sub_11bd7bc(); // no-return
      v23 = sub_723164(v13,0);
      v19 = SUB168(v23,8);
      v18 = SUB168(v23,0);
      v16 = SUB168(v21,0);
      v17 = SUB168(v21,8);
    }
  }
  v11 = *dat_1884020;
  if ((*(uint1 *)(v11 + 0x10a) & 1) && (!*(int4 *)(v11 + 0xbc)))
    sub_11a71d4(v11);
  v14 = sub_e02a10(0,v16,v17,v18,v19,0); // tail-call
  return v14;
}

// Function: sub_61c2b8 @ 0x61c2b8
undefined16 sub_61c2b8(void *a0,unsigned int a1)
{
  int8 *v1; // ram 0x1884020 | x19
  int4 v2; // w0
  int8 v3; // x0 | x19
  int8 v4; // x0
  unsigned long v5; // x0
  char v6 [16]; // x1:x0
  unsigned long v7; // x1
  int8 v8; // x20
  
  if (!(dat_195e2a9 & 1)) {
    sub_11951ec(*dat_18ae490);
    dat_195e2a9 = 1;
  }
  v2 = sub_61c388(a0,a1);
  v1 = dat_1884020;
  if (1 <= v2) { // branch-flip
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    v8 = *(int8 *)(((int8 *)a0)[3] + 0x390);
    if (!v8)
      sub_11bd7bc(); // no-return
    v3 = sub_fbbd68(v8,a1,*dat_1857ef8);
    if (!v3)
      sub_11bd7bc(); // no-return
    v5 = *(unsigned long *)(v3 + 0x10);
    v7 = *(unsigned long *)(v3 + 0x18);
  }
  else {
    v4 = *dat_1884020;
    if ((*(uint1 *)(v4 + 0x10a) & 1) && (!*(int4 *)(v4 + 0xbc))) {
      sub_11a71d4(v4);
      v4 = *v1;
    }
    v5 = *(unsigned long *)(*(int8 *)(v4 + 0xa0) + 0x10);
    v7 = *(unsigned long *)(*(int8 *)(v4 + 0xa0) + 0x18);
  }
  *(unsigned long *)&v6[8] = v7;
  *(unsigned long *)v6 = v5;
  return *(unsigned __int128 *)v6;
}

// Function: sub_61b774 @ 0x61b774
unsigned long sub_61b774(unsigned long a0,unsigned int a1)
{
  unsigned long v1; // x3
  unsigned long v2; // x4
  int8 *v3; // ram 0x1884020 | x27
  int8 *v4; // ram 0x1886c90 | x28
  int8 v5; // x0
  int8 v6; // x0
  int8 v7; // x0 | x27
  uint8 v8; // x0
  int8 v9; // x0
  int8 v10; // x0
  int8 v11; // x0 | x23
  unsigned long v12; // x0 | x21 | x23
  unsigned long v13; // x1 | x22 | x24
  unsigned long v14; // x0 | x25
  unsigned long v15; // x1 | x26
  unsigned __int128 v16; // x1:x0
  unsigned __int128 v17; // x1:x0
  unsigned __int128 v18; // x1:x0
  unsigned __int128 v19; // x1:x0
  
  if (!(dat_195e29f & 1)) {
    sub_11951ec(*dat_1898d98);
    dat_195e29f = 1;
  }
  if ((int4)sub_61bbd4((void *)a0,a1) > 0)
    return 1;
  v16 = sub_61c2b8((void *)a0,a1);
  v17 = sub_61bc60(a0,a1);
  v5 = *dat_188d680;
  if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc)))
    sub_11a71d4(v5);
  v18 = sub_aae93c(0,0);
  v4 = dat_1886c90;
  v15 = SUB168(v18,8);
  v14 = SUB168(v18,0);
  v6 = *dat_1886c90;
  if ((*(uint1 *)(v6 + 0x10a) & 1) && (!*(int4 *)(v6 + 0xbc)))
    sub_11a71d4(v6);
  v7 = sub_722e14(0,0);
  if (!v7)
    sub_11bd7bc(); // no-return
  v8 = sub_722abc(v7,0);
  v3 = dat_1884020;
  v12 = SUB168(v16,0);
  v13 = SUB168(v16,8);
  if (v8 & 1) {
    v9 = *dat_1884020;
    if ((*(uint1 *)(v9 + 0x10a) & 1) && (!*(int4 *)(v9 + 0xbc))) {
      sub_11a71d4(v9);
      v9 = *v3;
    }
    v1 = *(unsigned long *)(*(int8 *)(v9 + 0xa0) + 0x10);
    v2 = *(unsigned long *)(*(int8 *)(v9 + 0xa0) + 0x18);
    if (sub_e01620(0,SUB168(v17,0),SUB168(v17,8),v1,v2,0) & 1) {
      v10 = *v4;
      if ((*(uint1 *)(v10 + 0x10a) & 1) && (!*(int4 *)(v10 + 0xbc)))
        sub_11a71d4(v10);
      v11 = sub_722e14(0,0);
      if (!v11)
        sub_11bd7bc(); // no-return
      v19 = sub_723164(v11,0);
      v15 = SUB168(v19,8);
      v14 = SUB168(v19,0);
      v12 = SUB168(v17,0);
      v13 = SUB168(v17,8);
    }
  }
  v9 = *dat_1884020;
  if ((*(uint1 *)(v9 + 0x10a) & 1) && (!*(int4 *)(v9 + 0xbc)))
    sub_11a71d4(v9);
  return ((sub_e02820(0,v12,v13,v14,v15,0) & 1) && ((int4)sub_61c388(a0,a1) > 0));
}

// Function: sub_786634 @ 0x786634
void sub_786634(float4 a0,struct_2 *a1)
{
  unsigned long v1; // stack - 0x70
  unsigned long v2; // stack - 0x58
  unsigned long v3; // stack - 0x60
  unsigned long v4; // stack - 0x68
  int8 v5; // x0
  int8 v6; // x20
  int8 v7; // x20
  float4 v8; // s0 | s8
  float4 v9; // s0 | s8
  float4 v10; // s9
  unsigned int v11; // s10
  unsigned int v12; // s10
  float4 v13; // s11
  float4 v14; // s12
  
  if (!(dat_195ef41 & 1)) {
    sub_11951ec(*dat_1891b78);
    dat_195ef41 = 1;
  }
  a1->field_0x18 = a0;
  v9 = a1->field_0x3c;
  v5 = *dat_1877020;
  v8 = v9;
  if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc))) {
    sub_11a71d4(v5);
    v8 = a1->field_0x3c;
  }
  v6 = a1->field_0x28;
  if (!v6)
    sub_11bd7bc(); // no-return
  v11 = *(unsigned int *)(v6 + 0x3c);
  v10 = a1->field_0x44 * a0;
  v2 = 0;
  sub_112566c(0,v8 + v8 + -1.0f,&v2,0);
  v3 = 0;
  sub_112566c(a1->field_0x38,FLOAT_FLOOR(v9 * a0),&v3,0);
  if (!v6)
    sub_11bd7bc(); // no-return
  sub_a1e004(v11,v10,(unsigned int)v2,((unsigned int *)&v2)[1],(unsigned int)v3,((unsigned int *)&v3)[1],v6,0);
  v14 = a1->field_0x44;
  v7 = a1->field_0x30;
  v13 = a1->field_0x3c - FLOAT_FLOOR(v9 * a0);
  if (!v7)
    sub_11bd7bc(); // no-return
  v12 = *(unsigned int *)(v7 + 0x3c);
  v4 = 0;
  sub_112566c(0,v13,&v4,0);
  v1 = 0;
  sub_112566c(a1->field_0x38,v13,&v1,0);
  if (!v7)
    sub_11bd7bc(); // no-return
  sub_a1e004(v12,v14 - v10,(unsigned int)v4,((unsigned int *)&v4)[1],(unsigned int)v1,((unsigned int *)&v1)[1],v7,0);
}

