// Function: sub_6a0610 @ 0x6a0610
void sub_6a0610(struct_0 *a0)
{
  sub_6a09cc(a0,0); // tail-call
}

// Function: sub_6a09cc @ 0x6a09cc
void sub_6a09cc(struct_0 *a0,uint8 a1)
{
  unsigned long *v1; // ram 0x1854fc8 | ram 0x18acca8 | x8 | x9
  int4 v2; // w0 | w22
  unsigned int v3; // w0 | w23
  int4 v4; // w0
  unsigned int v5; // w0 | w22
  unsigned int v6; // w0 | w23
  int4 v7; // w0 | w20
  int4 v8; // w0 | w21
  int8 v9; // x0 | x21
  int8 v10; // x0 | x21
  int8 v11; // x0 | x22
  int8 v12; // x0 | x23
  int8 v13; // x0 | x21
  int8 v14; // x0 | x20
  int8 v15; // x0 | x21
  int8 v16; // x0 | x20
  int8 v17; // x0 | x21
  
  if (!(dat_195e750 & 1)) {
    sub_11951ec(*dat_18af068);
    dat_195e750 = 1;
  }
  v9 = sub_854be4(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  v10 = sub_854c88(v9,0);
  if (!a0->field_0x148)
    sub_11bd7bc(); // no-return
  v11 = sub_5cd4a8(a0->field_0x148,0);
  if (!v11)
    sub_11bd7bc(); // no-return
  v2 = sub_896d70(v11,0);
  v3 = sub_69d490(a0);
  if (!v10)
    sub_11bd7bc(); // no-return
  v4 = sub_61850c(v10,v3,0);
  v1 = dat_18acca8;
  if (v2 <= v4)
    v1 = dat_1854fc8;
  sub_7a8a68(0,*v1,0,0);
  v5 = sub_69d490(a0);
  if (!a0->field_0x148)
    sub_11bd7bc(); // no-return
  v12 = sub_5cd4a8(a0->field_0x148,0);
  if (!v12)
    sub_11bd7bc(); // no-return
  v6 = sub_896d70(v12,0);
  if (!v10)
    sub_11bd7bc(); // no-return
  sub_617f80(v10,v5,v6,0);
  v13 = sub_60cf78(v10,0);
  if (!v13)
    sub_11bd7bc(); // no-return
  a0->field_0x1a4 = *(unsigned int *)(v13 + 0xa4);
  if ((a0->field_0xe8) || (a1 & 1)) {
    a0->field_0xe8 = 0;
    if (!a0->field_0x148)
      sub_11bd7bc(); // no-return
    v14 = sub_5cd4a8(a0->field_0x148,0);
    if (!v14)
      sub_11bd7bc(); // no-return
    v7 = sub_896d70(v14,0);
    if (!a0->field_0x148)
      sub_11bd7bc(); // no-return
    v15 = sub_5cd4a8(a0->field_0x148,0);
    if (!v15)
      sub_11bd7bc(); // no-return
    if (v7 < (int4)sub_8970f8(v15,0)) {
      if (!a0->field_0x148)
        sub_11bd7bc(); // no-return
      v16 = sub_5cd4a8(a0->field_0x148,0);
      if (!a0->field_0x148)
        sub_11bd7bc(); // no-return
      v17 = sub_5cd4a8(a0->field_0x148,0);
      if (!v17)
        sub_11bd7bc(); // no-return
      v8 = sub_896d70(v17,0);
      if (!v16)
        sub_11bd7bc(); // no-return
      sub_896d78(v16,v8 + 1,0);
      sub_6a0c74(a0); // return-dupe, tail-call
      return;
    }
  }
  sub_69e408(a0);
  sub_6a0c74(a0);
  return;
}

// Function: sub_73ca3c @ 0x73ca3c
void sub_73ca3c(void *a0,unsigned int a1)
{
  unsigned long *v1; // ram 0x1864c70 | x21
  unsigned long *v2; // ram 0x1889e40 | x22
  unsigned long v3; // stack - 0x60
  char v4; // w0
  int8 v5; // x0 | x20
  int8 v6; // x0 | x20
  unsigned long v7; // x1
  unsigned long v8; // stack - 0x58
  unsigned long v9; // stack - 0x50
  unsigned long v10; // stack - 0x48
  
  if (!(dat_195ecf4 & 1)) {
    sub_11951ec(*dat_189e868);
    dat_195ecf4 = 1;
  }
  v9 = 0;
  v10 = 0;
  v3 = 0;
  v8 = 0;
  v4 = sub_83ae20(0,a1,0);
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v5 = sub_ff4174(((int8 *)a0)[3],*dat_188f3b0);
  if (!v5)
    sub_11bd7bc(); // no-return
  sub_9ef740(&v3,v5,*dat_185e630);
  v2 = dat_1889e40;
  v1 = dat_1864c70;
  while (v7 = *v1, sub_97942c(&v3,v7) & 1) {
    v6 = sub_979494(&v3,*v2);
    if (!v6)
      sub_11bd7bc(); // no-return
    *(char *)(v6 + 0x10) = v4;
    *(char *)(v6 + 0x11) = v4;
  }
  sub_9793c4(&v3,*dat_18a2fa0);
}

// Function: sub_60dd08 @ 0x60dd08
void sub_60dd08(void *a0,int4 a1)
{
  int8 v1; // x0
  int8 v2; // x19
  
  if (!(dat_195e26a & 1)) {
    sub_11951ec(*dat_18ae5a0);
    dat_195e26a = 1;
  }
  if (1 <= a1) {
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    sub_612e80(a0,*(int8 *)(((int8 *)a0)[3] + 0x80) + a1);
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v2 = *(int8 *)(((int8 *)a0)[3] + 0x80);
  v1 = *dat_18730e0;
  if ((*(uint1 *)(v1 + 0x10a) & 1) && (!*(int4 *)(v1 + 0xbc)))
    sub_11a71d4(v1);
  sub_11ed8e8(0,v2,0); // tail-call
}

// Function: sub_60ddb4 @ 0x60ddb4
void sub_60ddb4(void *a0,int4 a1)
{
  unsigned int v1; // w19
  int8 v2; // x0
  
  if (!(dat_195e269 & 1)) {
    sub_11951ec(*dat_188b440);
    dat_195e269 = 1;
  }
  if (1 <= a1) {
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    sub_612f90(a0,*(int4 *)(((int8 *)a0)[3] + 0x94) + a1);
  }
  sub_614de4(a0);
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v1 = *(unsigned int *)(((int8 *)a0)[3] + 0x94);
  v2 = *dat_18730e0;
  if ((*(uint1 *)(v2 + 0x10a) & 1) && (!*(int4 *)(v2 + 0xbc)))
    sub_11a71d4(v2);
  sub_11ed7c0(0,v1,0); // tail-call
}

// Function: sub_a55c08 @ 0xa55c08
void sub_a55c08(unsigned long a0,int8 *a1)
{
  unsigned long *v1; // x0
  int8 v2; // x8
  int4 *v3; // x10
  uint8 v4; // x11
  
  if (!(dat_1960636 & 1)) {
    sub_11951ec(*dat_185aba0);
    dat_1960636 = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v2 = *a1;
  if (*(uint2 *)(v2 + 0x102)) {
    v4 = 0;
    v3 = (int4 *)(*(int8 *)(v2 + 0x98) + 8);
    do {
      if (*(int8 *)&v3[-2] == *dat_189f788) {
        v1 = (unsigned long *)(v2 + (*v3 + 0x28U) * 0x10UL + 0x110);
        (*(code *)*v1)(a1,v1[1]); // return-dupe, jump-as-call
        return;
      }
      v4 += 1;
      v3 = &v3[4];
    } while (v4 < *(uint2 *)(v2 + 0x102));
  }
  v1 = (unsigned long *)sub_118e4b4(a1,*dat_189f788,0x28);
  (*(code *)*v1)(a1,v1[1]);
  return;
}

// Function: sub_74078c @ 0x74078c
int8 sub_74078c(void *a0)
{
  int8 *v1; // ram 0x18aa880 | x23
  int8 v2; // x0
  unsigned long v3; // x0 | x21
  int8 v4; // x0
  int8 v5; // x0
  unsigned long v6; // x20
  unsigned long v7; // x22
  
  if (!(dat_195ed15 & 1)) {
    sub_11951ec(*dat_1869de8);
    dat_195ed15 = 1;
  }
  v1 = dat_18aa880;
  v6 = ((unsigned long *)a0)[0x23];
  v2 = *dat_18aa880;
  if ((*(uint1 *)(v2 + 0x10a) & 1) && (!*(int4 *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  if (!*(int8 *)(*(int8 *)(v2 + 0xa0) + 8)) {
    v7 = *dat_187f3f8;
    v3 = sub_11ca368(*dat_1866a80);
    sub_f1cc2c(v3,0,v7,*dat_187b508);
    v2 = *v1;
    if ((*(uint1 *)(v2 + 0x10a) & 1) && (!*(int4 *)(v2 + 0xbc))) {
      sub_11a71d4(v2);
      v2 = *v1;
    }
    *(unsigned long *)(*(int8 *)(v2 + 0xa0) + 8) = v3;
    v2 = *v1;
  }
  if ((*(uint1 *)(v2 + 0x10a) & 1) && (!*(int4 *)(v2 + 0xbc))) {
    sub_11a71d4(v2);
    v2 = *v1;
  }
  v4 = sub_ae9d98(0,v6,*(unsigned long *)(*(int8 *)(v2 + 0xa0) + 8),*dat_18863e0);
  if (v4)
    return v4;
  v5 = sub_ae9568(0,((int8 **)a0)[0x23],(void *)*dat_186b6b8); // tail-call
  return v5;
}

// Function: sub_83a790 @ 0x83a790
void sub_83a790(unsigned long a0,int8 a1)
{
  unsigned long *v1; // ram 0x185d590 | x25
  unsigned long *v2; // ram 0x1882088 | x22
  unsigned long *v3; // ram 0x18a6810 | x23
  unsigned long *v4; // ram 0x18b0068 | x24
  unsigned long v5; // d0 | stack - 0x88
  unsigned long v6; // d0 | stack - 0x70 | stack - 0x88
  unsigned int v7; // w0 | w20
  int8 v8; // x0
  int8 v9; // x0 | x20
  unsigned long v10; // x0 | x21
  unsigned long v11; // x1
  unsigned long v12; // q0 | stack - 0x80
  unsigned long v13; // stack - 0x78 | x8
  unsigned long v14; // q0 | stack - 0x68 | stack - 0x80
  unsigned long v15; // stack - 0x60 | stack - 0x78 | x8
  
  if (!(dat_195f56b & 1)) {
    sub_11951ec(*dat_1877c58);
    dat_195f56b = 1;
  }
  v8 = *dat_1855dd8;
  v14 = 0;
  v15 = 0;
  v6 = 0;
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  v9 = sub_aaf754(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  sub_10ca8bc(&v5,v9,*dat_18890e8);
  v4 = dat_18b0068;
  v3 = dat_18a6810;
  v2 = dat_1882088;
  v1 = dat_185d590;
  v15 = v13;
  v14 = v12;
  v6 = v5;
  while (v11 = *v2, sub_bb7d30(&v6,v11) & 1) {
    v7 = sub_bb7dfc(&v6,*v3);
    v10 = sub_11ca368(*v4);
    sub_ce1f90(v10,0);
    if (!a1)
      sub_11bd7bc(); // no-return
    sub_ff1e3c(a1,v7,v10,*v1);
  }
  sub_bb7d18(&v6,*dat_1876728);
}

// Function: sub_83a718 @ 0x83a718
void sub_83a718(void *a0)
{
  unsigned long v1; // x0 | x20
  
  if (!(dat_195f569 & 1)) {
    sub_11951ec(*dat_18ab390);
    dat_195f569 = 1;
  }
  sub_ce1f90(a0,0);
  v1 = sub_11ca368(*dat_18562f0);
  sub_ff0a5c(v1,*dat_18b27c0);
  ((unsigned long *)a0)[3] = v1;
  sub_83a790(v1); // tail-call
}

// Function: sub_83ae20 @ 0x83ae20
uint4 sub_83ae20(unsigned long a0,uint4 a1)
{
  uint1 v1; // w8
  int8 *v2; // ram 0x1884348 | x20
  int8 v3; // x0
  uint4 v4; // w1 | w19 | w8
  
  if (!(dat_195f573 & 1)) {
    sub_11951ec(*dat_1885fe8);
    dat_195f573 = 1;
  }
  v2 = dat_1884348;
  v3 = *dat_1884348;
  if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc))) {
    sub_11a71d4(v3);
    v3 = *v2;
  }
  v1 = *(uint1 *)(*(int8 *)(v3 + 0xa0) + 0x10);
  v4 = v1;
  if ((int4)a1 <= (int4)v1) { // branch-flip
    v4 = 0;
    if (0 <= (int4)a1)
      v4 = a1;
  }
  else if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc))) {
    sub_11a71d4(v3);
    v4 = *(uint1 *)(*(int8 *)(*v2 + 0xa0) + 0x10);
  }
  return v4;
}

// Function: sub_839fb8 @ 0x839fb8
void sub_839fb8(int8 a0)
{
  sub_5f15dc(0,(int8 *)(a0 + 0x20),0); // tail-call
}

// Function: sub_6a0cf4 @ 0x6a0cf4
void sub_6a0cf4(void *a0,int8 a1,int4 a2,int4 a3)
{
  unsigned int *v1; // x22
  unsigned long *v2; // ram 0x1879f00 | x24
  int4 v3; // stack - 0x44 | w8
  int4 v4; // stack - 0x48 | w8
  int4 v5; // stack - 0x4c | w8
  int8 v6; // x0 | x19
  unsigned long v7; // x0 | x23
  unsigned long v8; // x0 | x21
  int8 *v9; // x0 | x23
  unsigned long v10; // x0 | x21
  unsigned long v11; // x0 | x22
  unsigned long v12; // x0 | x21
  unsigned long v13; // x0 | x20
  int8 v14; // x8
  int8 v15; // x21 | x22
  
  if (!(dat_195e751 & 1)) {
    sub_11951ec(*dat_18957d8);
    dat_195e751 = 1;
  }
  v4 = 0;
  v3 = 0;
  v5 = 0;
  v6 = sub_11ca368(*dat_1883408);
  sub_1007b74(v6,*dat_189c9e8);
  if (!a1)
    sub_11bd7bc(); // no-return
  v3 = sub_614f18(a1,0) - a2;
  v7 = sub_d31d78(&v3,0);
  v2 = dat_1879f00;
  if (!v6)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v6,0x28,v7,*dat_1879f00);
  if (!a1)
    sub_11bd7bc(); // no-return
  v4 = sub_614de4(a1,0) - a3;
  v8 = sub_d31d78(&v4,0);
  if (!v6)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v6,0x29,v8,*v2);
  sub_1009e0c(v6,0x17,*dat_185db98,*v2);
  if (!((int8 *)a0)[0x1d])
    sub_11bd7bc(); // no-return
  v15 = *(int8 *)(((int8 *)a0)[0x1d] + 0x18);
  if (!v15)
    sub_11bd7bc(); // no-return
  v1 = (unsigned int *)(v15 + 0x58);
  v9 = (int8 *)sub_11ca2c8(*dat_1855948,v1);
  if (!v9)
    sub_11bd7bc(); // no-return
  v10 = (**(code **)(*v9 + 0x140))(v9,*(unsigned long *)(*v9 + 0x148));
  if (!v9)
    sub_11bd7bc(); // no-return
  *v1 = *(unsigned int *)sub_11ca788(v9);
  if (!((int8 *)a0)[0x1d])
    sub_11bd7bc(); // no-return
  v15 = *(int8 *)(((int8 *)a0)[0x1d] + 0x18);
  if (!v15)
    sub_11bd7bc(); // no-return
  v5 = *(uint1 *)(v15 + 0x5c) + 1;
  v11 = sub_d31d78(&v5,0);
  v14 = *dat_1874568;
  if ((*(uint1 *)(v14 + 0x10a) & 1) && (!*(int4 *)(v14 + 0xbc)))
    sub_11a71d4(v14);
  v12 = sub_cd2a7c(0,v10,v11,0);
  if (!v6)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v6,0x16,v12,*v2);
  v13 = sub_d31d78((int8)a0 + 0x1a4,0);
  if (!v6)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v6,0x31,v13,*v2);
  sub_9222b4(0,5,v6,0);
}

