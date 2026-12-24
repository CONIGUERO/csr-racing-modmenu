// Function: sub_617c4c @ 0x617c4c
unsigned long sub_617c4c(void *a0,unsigned long a1) // early-return
{
  int8 v1; // x0 | x19
  unsigned long v2; // x0 | x22
  unsigned long v3; // x2
  int8 v4; // x20
  unsigned long v5; // x21
  
  if (!(dat_195e275 & 1)) {
    sub_11951ec(*dat_189c468);
    dat_195e275 = 1;
  }
  v1 = sub_11ca368(*dat_188f0a8);
  sub_852784(v1,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(v1 + 0x10) = a1;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v4 = *(int8 *)(((int8 *)a0)[3] + 0x2a8);
  if (v4) {
    v5 = *dat_186f540;
    v2 = sub_11ca368(*dat_189bef0);
    sub_e704e4(v2,v1,v5,*dat_18681f0);
    v3 = *dat_1880fb0;
    return sub_10adde0(v4,v2,v3);
  }
  return 0;
}

// Function: sub_617d58 @ 0x617d58
bool sub_617d58(unsigned long a0,unsigned long a1)
{
  return sub_617c4c((void *)a0,a1) != 0;
}

// Function: sub_617b28 @ 0x617b28
unsigned long sub_617b28(void *a0,unsigned long a1)
{
  int8 v1; // x0 | x19
  unsigned long v2; // x0 | x21
  unsigned long v3; // x0
  struct_0 *v4; // x20
  unsigned long v5; // x22
  
  if (!(dat_195e274 & 1)) {
    sub_11951ec(*dat_18a5f20);
    dat_195e274 = 1;
  }
  v1 = sub_11ca368(*dat_1895878);
  sub_8526b0(v1,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(v1 + 0x10) = a1;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v4 = *(struct_0 **)(((int8 *)a0)[3] + 0x2a8);
  v5 = *dat_186f7c8;
  v2 = sub_11ca368(*dat_189bef0);
  sub_e704e4(v2,v1,v5,*dat_18681f0);
  if (!v4)
    sub_11bd7bc(); // no-return
  v3 = sub_10adde0(v4,v2,(void *)*dat_1880fb0); // tail-call
  return v3;
}

// Function: sub_611ffc @ 0x611ffc
unsigned long sub_611ffc(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(unsigned long *)(((int8 *)a0)[3] + 0x2a8);
}

// Function: sub_611fd0 @ 0x611fd0
void sub_611fd0(void *a0,unsigned long a1)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  *(unsigned long *)(((int8 *)a0)[3] + 0x2a8) = a1;
}

// Function: sub_617774 @ 0x617774
unsigned long sub_617774(void *a0) // return-dupe
{
  int8 v1; // x0 | x20
  unsigned long v2; // x1
  int8 v3; // x19 | x20
  
  if (!(dat_195e26e & 1)) {
    sub_11951ec(*dat_185e4e8);
    dat_195e26e = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v3 = *(int8 *)(((int8 *)a0)[3] + 0x2a8);
  if (!v3)
    sub_11bd7bc(); // no-return
  v2 = *dat_1896f00;
  if (sub_10af39c(v3,v2))
    return 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  *(unsigned long *)(((int8 *)a0)[3] + 0x2a0) = *dat_1875398;
  v1 = sub_11ca368(*dat_1899818);
  sub_73b9cc(v1,0);
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  if (!v1)
    sub_11bd7bc(); // no-return
  sub_73ba3c(v1,*(unsigned long *)(((int8 *)a0)[3] + 0x2a0),0);
  if (((int8 *)a0)[3]) {
    v3 = *(int8 *)(((int8 *)a0)[3] + 0x2a8);
    if (v3) {
      sub_10ad4d8(v3,v1,*dat_18976d8);
      return 1;
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_6185a0 @ 0x6185a0
bool sub_6185a0(void *a0,int8 a1,unsigned long a2,int8 *a3,int4 a4) // return-dupe
{
  int4 v1; // w0 | w24
  int4 v2; // w0 | w23
  int4 v3; // w0
  int4 v4; // w0
  int8 v5; // x0 | x19
  int8 v6; // x0
  unsigned long v7; // x0 | x21
  void *v8; // x2
  struct_0 *v9; // x20
  unsigned long v10; // x22
  
  if (!(dat_195e280 & 1)) {
    sub_11951ec(*dat_18a4dd8);
    dat_195e280 = 1;
  }
  v5 = sub_11ca368(*dat_188d7c8);
  sub_8524f4(v5,0);
  if (!v5)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(v5 + 0x10) = a2;
  if (a4 == 6)
    return 0;
  v6 = *dat_1899ba0;
  if ((*(uint1 *)(v6 + 0x10a) & 1) && (!*(int4 *)(v6 + 0xbc)))
    sub_11a71d4(v6);
  if (sub_111e820(0,a1,0,0) & 1) { // branch-flip
    if (!a1)
      sub_11bd7bc(); // no-return
    v1 = sub_73f9e8(a1,0);
    v2 = sub_73fa88(a1,0);
  }
  else {
    v2 = 0;
    v1 = 0;
  }
  if (a3) {
    v2 = (**(code **)(*a3 + 0x150))(a3,*(unsigned long *)(*a3 + 0x158));
    v1 = 0;
  }
  v3 = sub_614f18(a0);
  if ((a4 == 1) && (v3 < v1))
    return (bool)2;
  v4 = sub_614de4(a0);
  if ((a4 == 2) && (v4 < v2))
    return (bool)3;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  if (!*(char *)(((int8 *)a0)[3] + 0x224))
    return 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v9 = *(struct_0 **)(((int8 *)a0)[3] + 0x2a8);
  v10 = *dat_187d580;
  v7 = sub_11ca368(*dat_189bef0);
  sub_e704e4(v7,v5,v10,*dat_18681f0);
  if (!v9)
    sub_11bd7bc(); // no-return
  v8 = (void *)*dat_1880fb0;
  return sub_10adde0(v9,v7,v8) != 0;
}

// Function: sub_61879c @ 0x61879c
unsigned long sub_61879c(void *a0,int8 a1,unsigned long a2,int8 *a3,int4 a4) // return-dupe x2
{
  unsigned int v1; // w0 | w21
  unsigned int v2; // w0 | w23
  int8 v3; // x22 | x8
  
  if (!a1)
    sub_11bd7bc(); // no-return
  v1 = sub_73f9e8(a1,0);
  v2 = sub_73fa88(a1,0);
  if (a3) {
    v2 = (**(code **)(*a3 + 0x150))(a3,*(unsigned long *)(*a3 + 0x158));
    v1 = 0;
  }
  v3 = ((int8 *)a0)[3];
  if (!v3)
    sub_11bd7bc(); // no-return
  *(unsigned int *)(v3 + 0x378) = *(unsigned int *)(v3 + 0x13c);
  if (a4 == 2) {
    sub_60ddb4(a0,v2);
    return 0;
  }
  if (a4 == 1)
    sub_60dd08(a0,v1);
  return 0;
}

// Function: sub_618ba0 @ 0x618ba0
void sub_618ba0(struct_1 *a0,unsigned long a1,unsigned int a2,uint8 a3) // return-dupe
{
  int8 *v1; // ram 0x1874568 | x24
  int8 v2; // x0 | x23
  int8 v3; // x0 | x23
  int8 v4; // x0 | x23
  int8 v5; // x0 | x23
  int8 v6; // x0
  int8 v7; // x0 | x22
  unsigned long v8; // x0
  unsigned long v9; // x2
  int8 v10; // x21
  int8 v11; // x21
  int8 v12; // x23
  int8 v13; // x23
  unsigned long v14; // x23
  
  if (!(dat_195e283 & 1)) {
    sub_11951ec(*dat_1888bc0);
    dat_195e283 = 1;
  }
  if (!a0->field_0x18)
    sub_11bd7bc(); // no-return
  if (!*(char *)(a0->field_0x18 + 0x224)) {
    v2 = sub_854be4(0,0);
    if (!v2)
      sub_11bd7bc(); // no-return
    v3 = sub_854c88(v2,0);
    if (!v3)
      sub_11bd7bc(); // no-return
    if (!*(int8 *)(v3 + 0x18))
      sub_11bd7bc(); // no-return
    v12 = *(int8 *)(*(int8 *)(v3 + 0x18) + 0x2a8);
    if (!v12)
      sub_11bd7bc(); // no-return
    sub_10adc24(v12,*dat_18ae350);
    v4 = sub_854be4(0,0);
    if (!v4)
      sub_11bd7bc(); // no-return
    v5 = sub_854c88(v4,0);
    v1 = dat_1874568;
    if (!v5)
      sub_11bd7bc(); // no-return
    v13 = *(int8 *)(v5 + 0x18);
    v6 = *dat_1874568;
    if ((*(uint1 *)(v6 + 0x10a) & 1) && (!*(int4 *)(v6 + 0xbc))) {
      sub_11a71d4(v6);
      v6 = *v1;
    }
    if (!v13)
      sub_11bd7bc(); // no-return
    *(unsigned long *)(v13 + 0x2a0) = **(unsigned long **)(v6 + 0xa0);
    if (!a0->field_0x18)
      sub_11bd7bc(); // no-return
    *(char *)(a0->field_0x18 + 0x224) = 1;
  }
  v1 = dat_1874568;
  if (!a0->field_0x18)
    sub_11bd7bc(); // no-return
  v14 = *(unsigned long *)(a0->field_0x18 + 0x2a0);
  v6 = *dat_1874568;
  if ((*(uint1 *)(v6 + 0x10a) & 1) && (!*(int4 *)(v6 + 0xbc))) {
    sub_11a71d4(v6);
    v6 = *v1;
  }
  v9 = **(unsigned long **)(v6 + 0xa0);
  if (sub_cd1a08(0,v14,v9,0) & 1) {
    if (!a0->field_0x18)
      sub_11bd7bc(); // no-return
    *(unsigned long *)(a0->field_0x18 + 0x2a0) = a1;
  }
  if (a3 & 1)
    return;
  v7 = sub_11ca368(*dat_1899818);
  sub_73b9cc(v7,0);
  if (!v7)
    sub_11bd7bc(); // no-return
  sub_73ba3c(v7,a1,0);
  *(unsigned int *)(v7 + 0x48) = a2;
  if (a0->field_0x18) {
    v10 = *(int8 *)(a0->field_0x18 + 0x2a8);
    if (!v10)
      sub_11bd7bc(); // no-return
    sub_10ad4d8(v10,v7,*dat_18976d8);
    v8 = sub_618124(sub_60cf78(a0));
    a0->field_0x38 = v8;
    if (a0->field_0x18) {
      v11 = *(int8 *)(a0->field_0x18 + 0x2b8);
      if (v11) {
        sub_10ad4d8(v11,a1,*dat_1882b60);
        a0->field_0x40 = a1;
        return;
      }
      sub_11bd7bc(); // no-return
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_618f44 @ 0x618f44
unsigned long sub_618f44(unsigned long a0,unsigned long a1) // return-dupe
{
  int4 v1; // w0 | w20
  int8 v2; // x0
  
  if (!(dat_195e285 & 1)) {
    sub_11951ec(*dat_18a0e18);
    dat_195e285 = 1;
  }
  if (!**(int8 **)(*dat_188d518 + 0xa0))
    sub_11bd7bc(); // no-return
  v2 = sub_120e890(**(int8 **)(*dat_188d518 + 0xa0),a1,0);
  if (!v2)
    return 1;
  v1 = sub_120d350(v2,0);
  if (0 <= sub_614de4(a0) - v1) {
    sub_60ddb4(a0,v1);
    return 1;
  }
  return 0;
}

// Function: sub_60cf78 @ 0x60cf78
int8 sub_60cf78(void *a0)
{
  unsigned long v1; // x0 | x21
  int8 v2; // x0 | x20
  struct_0 *v3; // x20
  unsigned long v4; // x22
  
  if (!(dat_195e272 & 1)) {
    sub_11951ec(*dat_18904b0);
    dat_195e272 = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v3 = *(struct_0 **)(((int8 *)a0)[3] + 0x2a8);
  v4 = *dat_185c438;
  v1 = sub_11ca368(*dat_189bef0);
  sub_e704e4(v1,a0,v4,*dat_18681f0);
  if (!v3)
    sub_11bd7bc(); // no-return
  v2 = sub_10adde0(v3,v1,(void *)*dat_1880fb0);
  if (!v2) {
    v2 = sub_11ca368(*dat_1899818);
    sub_73b9cc(v2,0);
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    if (!v2)
      sub_11bd7bc(); // no-return
    sub_73ba3c(v2,*(unsigned long *)(((int8 *)a0)[3] + 0x2a0),0);
  }
  return v2;
}

// Function: sub_611f58 @ 0x611f58
void sub_611f58(struct_2 *a0,unsigned long a1)
{
  unsigned long v1; // x0
  
  if (!a0->field_0x18)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(a0->field_0x18 + 0x2a0) = a1;
  v1 = sub_60cf78(a0);
  a0->field_0x38 = sub_618124(v1);
}

// Function: sub_60cac4 @ 0x60cac4
unsigned long sub_60cac4(void *a0)
{
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  return *(unsigned long *)(((int8 *)a0)[3] + 0x2a0);
}

// Function: sub_6225f4 @ 0x6225f4
void sub_6225f4(void *a0)
{
  unsigned long v1; // x0 | x22
  unsigned long v2; // x0 | x21
  unsigned long v3; // x0 | x22
  unsigned long v4; // x3
  unsigned long v5; // x3
  unsigned long v6; // x20
  unsigned long v7; // x20
  unsigned long v8; // x21
  
  if (!(dat_195e2da & 1)) {
    sub_11951ec(*dat_189bd88);
    dat_195e2da = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  if (!*(char *)(((int8 *)a0)[3] + 0x224))
    return;
  if (((int8 *)a0)[3]) {
    v6 = *(unsigned long *)(((int8 *)a0)[3] + 0x2a8);
    v8 = *dat_1883880;
    v1 = sub_11ca368(*dat_18a4930);
    sub_f1cc2c(v1,a0,v8,*dat_187d690);
    v4 = *dat_185f840;
    if (!(sub_98e754(0,v6,v1,v4) & 1)) {
      sub_622758(a0); // tail-call
      return;
    }
    if (**(int8 **)(*dat_1854f18 + 0xa0)) {
      v2 = sub_684524(**(int8 **)(*dat_1854f18 + 0xa0),0);
      v7 = *dat_189e0d0;
      v3 = sub_11ca368(*dat_1861640);
      sub_f1cc2c(v3,a0,v7,*dat_18ad7b8);
      v5 = *dat_185ddf8;
      if (!(sub_98e754(0,v2,v3,v5) & 1)) {
        sub_622758(a0);
        return;
      }
      return;
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_617d2c @ 0x617d2c
bool sub_617d2c(unsigned long a0,unsigned long a1) // return-dupe
{
  int8 v1; // x0
  
  v1 = sub_617c4c((void *)a0,a1);
  return ((v1 != 0) && (*(char *)(v1 + 0xb0) != '\0'));
}

// Function: sub_617d74 @ 0x617d74
unsigned int sub_617d74(void *a0,unsigned long a1)
{
  void *v1; // x2
  struct_3 *v2; // x20
  
  if (!(dat_195e276 & 1)) {
    sub_11951ec(*dat_1857020);
    dat_195e276 = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v2 = *(struct_3 **)(((int8 *)a0)[3] + 0x2b8);
  if (!v2)
    sub_11bd7bc(); // no-return
  v1 = (void *)*dat_18a4a40;
  return sub_10adc70(v2,a1,v1); // tail-call
}

