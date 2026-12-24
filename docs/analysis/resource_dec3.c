// Function: sub_618470 @ 0x618470
unsigned long sub_618470(void *a0)
{
  return ((unsigned long *)a0)[7];
}

// Function: sub_618124 @ 0x618124
int8 sub_618124(unsigned long a0,struct_1 *a1)
{
  unsigned long *v1; // ram 0x1879c88 | x26
  unsigned long *v2; // ram 0x1882088 | x24
  unsigned long *v3; // ram 0x18a6810 | x25
  unsigned long v4; // d0 | stack - 0x88
  unsigned long v5; // d0 | stack - 0x70 | stack - 0x88
  unsigned int v6; // w0 | w21
  int8 v7; // x0 | x19
  int8 v8; // x0
  int8 v9; // x0 | x21
  int8 v10; // x0 | x22
  int8 v11; // x0 | x23
  int8 v12; // x0 | x22
  int8 v13; // x0 | x21
  unsigned long v14; // x1
  unsigned long v15; // q0 | stack - 0x80
  unsigned long v16; // stack - 0x78 | x8
  unsigned long v17; // q0 | stack - 0x68 | stack - 0x80
  unsigned long v18; // stack - 0x60 | stack - 0x78 | x8
  
  if (!(dat_195e27c & 1)) {
    sub_11951ec(*dat_18779d0);
    dat_195e27c = 1;
  }
  v17 = 0;
  v18 = 0;
  v5 = 0;
  v7 = sub_11ca368(*dat_187a838);
  sub_83a718(v7,0);
  if (!a1)
    sub_11bd7bc(); // no-return
  if (!v7)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(v7 + 0x10) = a1->field_0x10;
  v8 = *dat_1855dd8;
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  v9 = sub_aaf754(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  sub_10ca8bc(&v4,v9,*dat_18890e8);
  v3 = dat_18a6810;
  v2 = dat_1882088;
  v1 = dat_1879c88;
  v18 = v16;
  v17 = v15;
  v5 = v4;
  while (v14 = *v2, sub_bb7d30(&v5,v14) & 1) {
    v6 = sub_bb7dfc(&v5,*v3);
    if (!v7)
      sub_11bd7bc(); // no-return
    if (!*(int8 *)(v7 + 0x18))
      sub_11bd7bc(); // no-return
    v10 = sub_ff1b7c(*(int8 *)(v7 + 0x18),v6,*v1);
    if (!a1)
      sub_11bd7bc(); // no-return
    if (!a1->field_0x18)
      sub_11bd7bc(); // no-return
    v11 = sub_ff1b7c(a1->field_0x18,v6,*v1);
    if (!v11)
      sub_11bd7bc(); // no-return
    if (!v10)
      sub_11bd7bc(); // no-return
    *(char *)(v10 + 0x11) = *(char *)(v11 + 0x11);
    if (!v7)
      sub_11bd7bc(); // no-return
    if (!*(int8 *)(v7 + 0x18))
      sub_11bd7bc(); // no-return
    v12 = sub_ff1b7c(*(int8 *)(v7 + 0x18),v6,*v1);
    if (!a1)
      sub_11bd7bc(); // no-return
    if (!a1->field_0x18)
      sub_11bd7bc(); // no-return
    v13 = sub_ff1b7c(a1->field_0x18,v6,*v1);
    if (!v13)
      sub_11bd7bc(); // no-return
    if (!v12)
      sub_11bd7bc(); // no-return
    *(char *)(v12 + 0x10) = *(char *)(v13 + 0x10);
  }
  sub_bb7d18(&v5,*dat_1876728);
  return v7;
}

// Function: sub_618478 @ 0x618478
char sub_618478(unsigned long a0,unsigned int a1)
{
  int8 v1; // x0 | x20
  int8 v2; // x0 | x19
  
  if (!(dat_195e27e & 1)) {
    sub_11951ec(*dat_1885c68);
    dat_195e27e = 1;
  }
  v1 = sub_60cf78(a0);
  if (!v1)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v1 + 0x18))
    sub_11bd7bc(); // no-return
  v2 = sub_ff1b7c(*(int8 *)(v1 + 0x18),a1,*dat_1879c88);
  if (!v2)
    sub_11bd7bc(); // no-return
  return *(char *)(v2 + 0x10);
}

// Function: sub_61850c @ 0x61850c
char sub_61850c(unsigned long a0,unsigned int a1)
{
  int8 v1; // x0 | x20
  int8 v2; // x0 | x19
  
  if (!(dat_195e27f & 1)) {
    sub_11951ec(*dat_1881878);
    dat_195e27f = 1;
  }
  v1 = sub_60cf78(a0);
  if (!v1)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v1 + 0x18))
    sub_11bd7bc(); // no-return
  v2 = sub_ff1b7c(*(int8 *)(v1 + 0x18),a1,*dat_1879c88);
  if (!v2)
    sub_11bd7bc(); // no-return
  return *(char *)(v2 + 0x11);
}

// Function: sub_617f80 @ 0x617f80
void sub_617f80(void *a0,unsigned int a1,unsigned int a2)
{
  char v1; // w0
  int8 v2; // x0 | x22
  int8 v3; // x0 | x21
  unsigned long v4; // x0
  
  if (!(dat_195e27a & 1)) {
    sub_11951ec(*dat_187e6a8);
    dat_195e27a = 1;
  }
  v2 = sub_60cf78(a0);
  if (!v2)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v2 + 0x18))
    sub_11bd7bc(); // no-return
  v3 = sub_ff1b7c(*(int8 *)(v2 + 0x18),a1,*dat_1879c88);
  v1 = sub_83ae20(0,a2,0);
  if (!v3)
    sub_11bd7bc(); // no-return
  *(char *)(v3 + 0x11) = v1;
  v4 = sub_60cf78(a0);
  ((unsigned long *)a0)[7] = sub_618124(v4);
}

// Function: sub_618040 @ 0x618040
void sub_618040(void *a0,unsigned int a1,unsigned int a2)
{
  char v1; // w0
  int8 v2; // x0 | x22
  int8 v3; // x0 | x21
  unsigned long v4; // x0
  
  if (!(dat_195e27b & 1)) {
    sub_11951ec(*dat_188a508);
    dat_195e27b = 1;
  }
  v2 = sub_60cf78(a0);
  if (!v2)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v2 + 0x18))
    sub_11bd7bc(); // no-return
  v3 = sub_ff1b7c(*(int8 *)(v2 + 0x18),a1,*dat_1879c88);
  v1 = sub_83ae20(0,a2,0);
  if (!v3)
    sub_11bd7bc(); // no-return
  *(char *)(v3 + 0x10) = v1;
  v4 = sub_60cf78(a0);
  ((unsigned long *)a0)[7] = sub_618124(v4);
}

// Function: sub_618100 @ 0x618100
void sub_618100(void *a0)
{
  ((unsigned long *)a0)[7] = sub_618124();
}

// Function: sub_619110 @ 0x619110
unsigned long sub_619110(unsigned long a0,unsigned long a1,unsigned int a2) // return-dupe
{
  int4 v1; // w0 | w20
  int8 v2; // x0
  
  if (!(dat_195e288 & 1)) {
    sub_11951ec(*dat_1879360);
    dat_195e288 = 1;
  }
  if (!**(int8 **)(*dat_188d518 + 0xa0))
    sub_11bd7bc(); // no-return
  v2 = sub_120e920(**(int8 **)(*dat_188d518 + 0xa0),a1,a2,0);
  if (!v2)
    return 1;
  v1 = sub_120d350(v2,0);
  if (0 <= sub_614de4(a0) - v1) {
    sub_60ddb4(a0,v1);
    sub_60fa0c(a0);
    return 1;
  }
  return 0;
}

// Function: sub_6191d0 @ 0x6191d0
unsigned long sub_6191d0(unsigned long a0,unsigned long a1,int4 a2,int4 a3,uint4 a4) // return-dupe x2
{
  switch(a4) {
    case 1:
    case 3:
      if ((int4)sub_614f18(a0) < a2)
        return 0;
      if ((a4 & 0xfffffffe) != 2)
        return 1;
label_619230:
      if (a3 <= (int4)sub_614de4(a0))
        return 1;
      return 0;
    case 2:
      goto label_619230;
    case 4:
      return 1;
    default:
      return 1;
    
  }
}

// Function: sub_61925c @ 0x61925c
unsigned long sub_61925c(void *a0,unsigned long a1,uint4 a2,int4 a3,unsigned int a4)
{
  int8 v1; // x0 | x23
  int8 v2; // x0 | x20
  int8 v3; // x0 | x20
  
  switch(a2) {
    case 1:
    case 3:
      sub_60dd08(a0,a3);
      v1 = sub_60cf78(a0);
      if (!v1)
        sub_11bd7bc(); // no-return
      *(int4 *)(v1 + 0x7c) = *(int4 *)(v1 + 0x7c) + a3;
      if ((a2 & 0xfffffffe) != 2) break;
    case 2:
      sub_60ddb4(a0,a4);
      break;
    case 4:
      sub_615a6c(a0);
    
  }
  v2 = sub_60cf78(a0);
  if (!v2)
    sub_11bd7bc(); // no-return
  if (!*(int4 *)(v2 + 0x80))
    sub_92bc34(0,0x23,0);
  v3 = sub_60cf78(a0);
  if (!v3)
    sub_11bd7bc(); // no-return
  *(int4 *)(v3 + 0x80) = *(int4 *)(v3 + 0x80) + 1;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  *(char *)(((int8 *)a0)[3] + 0x225) = 1;
  return 1;
}

// Function: sub_61aa60 @ 0x61aa60
unsigned long sub_61aa60(void *a0,unsigned long a1,unsigned int a2) // return-dupe
{
  int8 v1; // x0 | x20
  unsigned long v2; // x0 | x22
  int8 v3; // x0
  int8 v4; // x0 | x19
  int8 v5; // x21
  unsigned long v6; // x23
  
  if (!(dat_195e298 & 1)) {
    sub_11951ec(*dat_18a6070);
    dat_195e298 = 1;
  }
  v1 = sub_11ca368(*dat_18a7e08);
  sub_8528ac(v1,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(v1 + 0x10) = a1;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v5 = *(int8 *)(((int8 *)a0)[3] + 0x2a8);
  v6 = *dat_189b0f0;
  v2 = sub_11ca368(*dat_189bef0);
  sub_e704e4(v2,v1,v6,*dat_18681f0);
  if (v5) {
    v3 = sub_10adde0(v5,v2,*dat_1880fb0);
    if (!v3)
      return 0;
    if (*(int8 *)(v3 + 0x18)) {
      v4 = sub_ff1b7c(*(int8 *)(v3 + 0x18),a2,*dat_1879c88);
      if (v4) {
        *(char *)(v4 + 0x10) = *(char *)(v4 + 0x10) + '\x01';
        return 1;
      }
      sub_11bd7bc(); // no-return
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_618ff4 @ 0x618ff4
unsigned long sub_618ff4(unsigned long a0,unsigned long a1,unsigned int a2)
{
  int8 v1; // x0
  unsigned long v2; // x0
  
  if (!(dat_195e286 & 1)) {
    sub_11951ec(*dat_185bf30);
    dat_195e286 = 1;
  }
  if (!**(int8 **)(*dat_188d518 + 0xa0))
    sub_11bd7bc(); // no-return
  v1 = sub_120e920(**(int8 **)(*dat_188d518 + 0xa0),a1,a2,0);
  if (v1) {
    v2 = sub_120d350(v1,0); // tail-call
    return v2;
  }
  return 0;
}

// Function: sub_74a03c @ 0x74a03c
void sub_74a03c(unsigned long a0,struct_1 *a1) // return-dupe
{
  unsigned long *v1; // ram 0x1879c88 | x26
  unsigned long *v2; // ram 0x1882088 | x24
  unsigned long *v3; // ram 0x18a6810 | x25
  unsigned long v4; // d0 | stack - 0x88
  unsigned long v5; // d0 | stack - 0x70 | stack - 0x88
  unsigned int v6; // w0 | w22
  int8 v7; // x0
  int8 v8; // x0 | x22
  int8 v9; // x0 | x23
  unsigned long v10; // x1
  unsigned long v11; // x21
  unsigned long v12; // q0 | stack - 0x80
  unsigned long v13; // stack - 0x78 | x8
  unsigned long v14; // q0 | stack - 0x68 | stack - 0x80
  unsigned long v15; // stack - 0x60 | stack - 0x78 | x8
  
  if (!(dat_195ed5d & 1)) {
    sub_11951ec(*dat_188ad80);
    dat_195ed5d = 1;
  }
  v14 = 0;
  v15 = 0;
  v5 = 0;
  if (!a1)
    return;
  v11 = a1->field_0x10;
  v7 = *dat_1855dd8;
  if ((*(uint1 *)(v7 + 0x10a) & 1) && (!*(int4 *)(v7 + 0xbc)))
    sub_11a71d4(v7);
  v8 = sub_aaf754(0,0);
  if (!v8)
    sub_11bd7bc(); // no-return
  sub_10ca8bc(&v4,v8,*dat_18890e8);
  v3 = dat_18a6810;
  v2 = dat_1882088;
  v1 = dat_1879c88;
  v15 = v13;
  v14 = v12;
  v5 = v4;
  while (v10 = *v2, sub_bb7d30(&v5,v10) & 1) {
    v6 = sub_bb7dfc(&v5,*v3);
    if (!a1->field_0x18)
      sub_11bd7bc(); // no-return
    v9 = sub_ff1b7c(a1->field_0x18,v6,*v1);
    if (!v9)
      sub_11bd7bc(); // no-return
    sub_74a1d4(a0,v11,v6,1,(uint1)*(char *)(v9 + 0x11));
  }
  sub_bb7d18(&v5,*dat_1876728);
}

// Function: sub_83aa44 @ 0x83aa44
void sub_83aa44(void *a0)
{
  unsigned long *v1; // ram 0x1879c88 | x24
  unsigned long *v2; // ram 0x1882088 | x22
  int8 *v3; // ram 0x1884348 | x25
  unsigned long *v4; // ram 0x18a6810 | x23
  unsigned long v5; // d0 | stack - 0x88
  unsigned long v6; // d0 | stack - 0x70 | stack - 0x88
  unsigned int v7; // w0 | w20
  int8 v8; // x0
  int8 v9; // x0 | x20
  int8 v10; // x0 | x20
  int8 v11; // x0
  unsigned long v12; // x1
  unsigned long v13; // q0 | stack - 0x80
  unsigned long v14; // stack - 0x78 | x8
  unsigned long v15; // q0 | stack - 0x68 | stack - 0x80
  unsigned long v16; // stack - 0x60 | stack - 0x78 | x8
  
  if (!(dat_195f56d & 1)) {
    sub_11951ec(*dat_18765e0);
    dat_195f56d = 1;
  }
  v8 = *dat_1855dd8;
  v15 = 0;
  v16 = 0;
  v6 = 0;
  if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
    sub_11a71d4(v8);
  v9 = sub_aaf754(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  sub_10ca8bc(&v5,v9,*dat_18890e8);
  v4 = dat_18a6810;
  v3 = dat_1884348;
  v2 = dat_1882088;
  v1 = dat_1879c88;
  v16 = v14;
  v15 = v13;
  v6 = v5;
  while (v12 = *v2, sub_bb7d30(&v6,v12) & 1) {
    v7 = sub_bb7dfc(&v6,*v4);
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    v10 = sub_ff1b7c(((int8 *)a0)[3],v7,*v1);
    v11 = *v3;
    if ((*(uint1 *)(v11 + 0x10a) & 1) && (!*(int4 *)(v11 + 0xbc))) {
      sub_11a71d4(v11);
      v11 = *v3;
    }
    if (!v10)
      sub_11bd7bc(); // no-return
    *(char *)(v10 + 0x11) = *(char *)(*(int8 *)(v11 + 0xa0) + 0x10);
  }
  sub_bb7d18(&v6,*dat_1876728);
}

// Function: sub_83c07c @ 0x83c07c
unsigned int sub_83c07c(void *a0)
{
  int8 *v1; // ram 0x187a838 | x22
  int8 *v2; // x0 | x19
  unsigned long v3; // x0 | x21
  int8 v4; // x2
  void *v5; // x3
  int8 v6; // x8
  unsigned long v7; // x20
  
  if (!(dat_195f570 & 1)) {
    sub_11951ec(*dat_18acb00);
    dat_195f570 = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v2 = (int8 *)sub_ff4174(((int8 *)a0)[3],*dat_188f3b0);
  v1 = dat_187a838;
  v6 = *dat_187a838;
  if (!**(int8 **)(v6 + 0xa0)) {
    v7 = *dat_188a758;
    v3 = sub_11ca368(*dat_1860460);
    sub_f1cc2c(v3,0,v7,*dat_186c6f0);
    **(unsigned long **)(*v1 + 0xa0) = v3;
    v6 = *v1;
  }
  v4 = **(int8 **)(v6 + 0xa0);
  v5 = (void *)*dat_18769f8;
  return sub_98dc48(0,v2,v4,v5); // tail-call
}

// Function: sub_838d80 @ 0x838d80
unsigned int sub_838d80(void *a0)
{
  int8 v1; // x0
  int8 v2; // x0 | x20
  int8 v3; // x0 | x20
  unsigned long v4; // x19
  
  if (!(dat_195f564 & 1)) {
    sub_11951ec(*dat_187f8c8);
    dat_195f564 = 1;
  }
  v1 = *dat_18b2650;
  if ((*(uint1 *)(v1 + 0x10a) & 1) && (!*(int4 *)(v1 + 0xbc)))
    sub_11a71d4(v1);
  v2 = sub_7e9e94(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  v3 = sub_7e9df4(v2,0);
  v4 = ((unsigned long *)a0)[2];
  if (!v3)
    sub_11bd7bc(); // no-return
  return sub_873aac(v3,v4,0); // tail-call
}

// Function: sub_838e20 @ 0x838e20
unsigned int sub_838e20(void *a0)
{
  int8 v1; // x0
  int8 v2; // x0 | x20
  int8 v3; // x0 | x20
  unsigned long v4; // x19
  
  if (!(dat_195f565 & 1)) {
    sub_11951ec(*dat_18a1390);
    dat_195f565 = 1;
  }
  v1 = *dat_18b2650;
  if ((*(uint1 *)(v1 + 0x10a) & 1) && (!*(int4 *)(v1 + 0xbc)))
    sub_11a71d4(v1);
  v2 = sub_7e9e94(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  v3 = sub_7e9df4(v2,0);
  v4 = ((unsigned long *)a0)[2];
  if (!v3)
    sub_11bd7bc(); // no-return
  return sub_873af4(v3,v4,0); // tail-call
}

// Function: sub_6a0f88 @ 0x6a0f88
void sub_6a0f88(struct_2 *a0)
{
  unsigned int *v1; // x25
  unsigned long *v2; // ram 0x188d4a8 | ram 0x189eed8 | x10 | x8 | x9
  int8 *v3; // ram 0x1874568 | x26
  int8 *v4; // ram 0x188d518 | x25
  int8 *v5; // ram 0x18ac1f0 | x20
  int4 v6; // stack - 0x64 | w8
  int4 v7; // w0 | w20
  unsigned int v8; // w0 | w23
  unsigned int v9; // w0 | w24
  int4 v10; // w0 | w23
  int4 v11; // w0 | w22
  unsigned int v12; // w0 | w25
  int4 v13; // w0 | w24
  unsigned int v14; // w0 | w22
  int8 v15; // x0 | x20
  int8 v16; // x0 | x20
  int8 v17; // x0
  int8 v18; // x0 | x20
  int8 v19; // x0 | x22
  uint8 v20; // x0
  int8 v21; // x0
  int8 v22; // x0 | x23
  int8 v23; // x0
  int8 v24; // x0 | x23
  int8 v25; // x0
  int8 v26; // x0 | x23
  int8 v27; // x0 | x23
  int8 v28; // x0 | x24
  int8 v29; // x0 | x24
  int8 v30; // x0
  int8 *v31; // x0 | x26
  unsigned long v32; // x0 | x24
  unsigned long v33; // x0 | x25
  unsigned long v34; // x0
  int8 v35; // x0 | x19
  int8 v36; // x0 | x19
  int8 v37; // x0 | x23
  int8 v38; // x0 | x24
  int8 v39; // x0 | x24
  int8 v40; // x0 | x20
  int8 v41; // x0 | x20
  int8 v42; // x0 | x21
  int8 v43; // x0 | x21
  unsigned long v44; // x0 | x21
  int8 v45; // x0 | x20
  unsigned long v46; // x0 | x23
  unsigned long v47; // x0 | x19
  int8 v48; // x0 | x19
  int8 v49; // x0 | x19
  int8 v50; // x8
  int8 v51; // x8
  unsigned long v52; // x8
  int8 v53; // x20
  unsigned long v54; // x21
  unsigned long v55; // x22
  int8 v56; // x23
  int8 v57; // x24 | x25
  unsigned long v58; // x27
  
  if (!(dat_195e752 & 1)) {
    sub_11951ec(*dat_186bdb8);
    dat_195e752 = 1;
  }
  v6 = 0;
  v50 = a0->field_0xe8;
  if (((v50 == 0) || (!*(int8 *)(v50 + 0x10))) || (!*(int8 *)(v50 + 0x18)))
    return;
  v15 = sub_8479ec(0,0);
  if (!v15)
    sub_11bd7bc(); // no-return
  v16 = sub_847c00(v15,0);
  if (!v16)
    sub_11bd7bc(); // no-return
  sub_91c68c(v16,1,0);
  v5 = dat_18ac1f0;
  v17 = *dat_18ac1f0;
  if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
    sub_11a71d4(v17);
    v17 = *v5;
  }
  if (!**(int8 **)(v17 + 0xa0))
    sub_11bd7bc(); // no-return
  sub_922328(**(int8 **)(v17 + 0xa0),5,0);
  v18 = sub_854be4(0,0);
  if (!v18)
    sub_11bd7bc(); // no-return
  v19 = sub_854c88(v18,0);
  if (!v19)
    sub_11bd7bc(); // no-return
  v7 = sub_614f18(v19,0);
  v20 = sub_614de4(v19,0);
  if (!a0->field_0xe8)
    sub_11bd7bc(); // no-return
  v8 = sub_69dbc8(v20,*(unsigned long *)(a0->field_0xe8 + 0x18));
  if (!a0->field_0xe8)
    sub_11bd7bc(); // no-return
  v9 = sub_69dc8c(a0,*(unsigned long *)(a0->field_0xe8 + 0x18));
  if (!a0->field_0xe8)
    sub_11bd7bc(); // no-return
  if (!v19)
    sub_11bd7bc(); // no-return
  sub_61925c((void *)v19,*(unsigned long *)(a0->field_0xe8 + 0x10),a0->field_0x1a8,v8,v9,0);
  v21 = *dat_1858db8;
  if ((*(uint1 *)(v21 + 0x10a) & 1) && (!*(int4 *)(v21 + 0xbc)))
    sub_11a71d4(v21);
  sub_5c9fdc(0,0);
  v22 = sub_69d4c4(a0);
  if (!v22)
    sub_11bd7bc(); // no-return
  if (((sub_839fcc(v22,0) & 1) && (a0->field_0x1a8 != 2)) && (a0->field_0x1a8 != 4)) {
    v37 = sub_11ca368(*dat_186c9b8);
    sub_120ce7c(v37,0);
    v25 = *dat_18b2650;
    if ((*(uint1 *)(v25 + 0x10a) & 1) && (!*(int4 *)(v25 + 0xbc)))
      sub_11a71d4(v25);
    v38 = sub_7e9e94(0,0);
    if (!v38)
      sub_11bd7bc(); // no-return
    v39 = sub_7e9db4(v38,0);
    if (!a0->field_0x198)
      sub_11bd7bc(); // no-return
    v12 = sub_73c0e0(a0->field_0x198,0);
    if (!v39)
      sub_11bd7bc(); // no-return
    v13 = sub_5baeb4(v39,v12,0);
    if (!v37)
      sub_11bd7bc(); // no-return
    *(float4 *)(v37 + 0x14) = (float4)(v13 * 0x3c);
    *(unsigned int *)(v37 + 0x28) = 2;
    if (!a0->field_0x198)
      sub_11bd7bc(); // no-return
    *(unsigned long *)(v37 + 0x30) = *(unsigned long *)(a0->field_0x198 + 0x10);
    *(unsigned int *)(v37 + 0x3c) = sub_69d490(a0);
    v4 = dat_188d518;
    if (!**(int8 **)(*dat_188d518 + 0xa0))
      sub_11bd7bc(); // no-return
    sub_120dc80(**(int8 **)(*dat_188d518 + 0xa0),v37,0);
    sub_69e408(a0);
    sub_6a0cf4(a0,v19,v7,v20 & 0xffffffff);
    v40 = sub_7e9e94(0,0);
    if (!v40)
      sub_11bd7bc(); // no-return
    v41 = sub_7e9ddc(v40,0);
    v42 = sub_7e9e94(0,0);
    if (!v42)
      sub_11bd7bc(); // no-return
    v43 = sub_7e9ddc(v42,0);
    if (!a0->field_0xe8)
      sub_11bd7bc(); // no-return
    if (!v43)
      sub_11bd7bc(); // no-return
    sub_91c038(v43,*(unsigned long *)(a0->field_0xe8 + 0x18),0);
    if (!v41)
      sub_11bd7bc(); // no-return
    sub_91bbd8();
    v53 = **(int8 **)(*v4 + 0xa0);
    if (!a0->field_0x198)
      sub_11bd7bc(); // no-return
    v54 = *(unsigned long *)(a0->field_0x198 + 0x10);
    v14 = sub_69d490(a0);
    if (!v53)
      sub_11bd7bc(); // no-return
    v44 = sub_120e920(v53,v54,v14,0);
    v45 = sub_855148(0,0);
    v55 = *dat_1855ea8;
    v46 = sub_11ca368(*dat_18ab610);
    sub_11589cc(v46,a0,v55,0);
    v47 = sub_5c76d4(0,v44,v46,0,0);
    if (!v45)
      sub_11bd7bc(); // no-return
    sub_8561b0(v45,v47,0,0,0);
    v48 = sub_8479ec(0,0);
    if (!v48)
      sub_11bd7bc(); // no-return
    v49 = sub_847c00(v48,0);
    if (!v49)
      sub_11bd7bc(); // no-return
    sub_91c68c(v49,0,0);
    v30 = *dat_18730e0;
    if ((*(uint1 *)(v30 + 0x10a) & 1) && (!*(int4 *)(v30 + 0xbc)))
      sub_11a71d4(v30);
    sub_11eb5b4(0,0);
  }
  else {
    v23 = *dat_187c530;
    if ((*(uint1 *)(v23 + 0x10a) & 1) && (!*(int4 *)(v23 + 0xbc)))
      sub_11a71d4(v23);
    v24 = sub_835b90(0,0);
    if (!v24)
      sub_11bd7bc(); // no-return
    sub_83642c(v24,0);
    if (!a0->field_0xe8)
      sub_11bd7bc(); // no-return
    v56 = *(int8 *)(a0->field_0xe8 + 0x10);
    if (!v56)
      sub_11bd7bc(); // no-return
    if (!a0->field_0xe8)
      sub_11bd7bc(); // no-return
    v57 = *(int8 *)(a0->field_0xe8 + 0x18);
    if (!v57)
      sub_11bd7bc(); // no-return
    if (!v19)
      sub_11bd7bc(); // no-return
    sub_61aa60((void *)v19,*(unsigned long *)(v56 + 0x10),*(unsigned int *)(v57 + 0x58),0);
    v25 = *dat_18b2650;
    if ((*(uint1 *)(v25 + 0x10a) & 1) && (!*(int4 *)(v25 + 0xbc)))
      sub_11a71d4(v25);
    v26 = sub_7e9e94(0,0);
    if (!v26)
      sub_11bd7bc(); // no-return
    v27 = sub_7e9ddc(v26,0);
    v28 = sub_7e9e94(0,0);
    if (!v28)
      sub_11bd7bc(); // no-return
    v29 = sub_7e9ddc(v28,0);
    if (!a0->field_0xe8)
      sub_11bd7bc(); // no-return
    if (!v29)
      sub_11bd7bc(); // no-return
    sub_91c038(v29,*(unsigned long *)(a0->field_0xe8 + 0x18),0);
    if (!v27)
      sub_11bd7bc(); // no-return
    sub_91bbd8();
    v30 = *dat_18730e0;
    if ((*(uint1 *)(v30 + 0x10a) & 1) && (!*(int4 *)(v30 + 0xbc)))
      sub_11a71d4(v30);
    sub_11eb5b4(0,0);
    v2 = dat_188d4a8;
    if (a0->field_0x1a8 != 4)
      v2 = dat_189eed8;
    v58 = *v2;
    if (!v19)
      sub_11bd7bc(); // no-return
    v10 = sub_614f18(v19,0);
    v11 = sub_614de4(v19,0);
    if (!a0->field_0xe8)
      sub_11bd7bc(); // no-return
    v57 = *(int8 *)(a0->field_0xe8 + 0x18);
    if (!v57)
      sub_11bd7bc(); // no-return
    v1 = (unsigned int *)(v57 + 0x58);
    v31 = (int8 *)sub_11ca2c8(*dat_1855948,v1);
    if (!v31)
      sub_11bd7bc(); // no-return
    v32 = (**(code **)(*v31 + 0x140))(v31,*(unsigned long *)(*v31 + 0x148));
    if (!v31)
      sub_11bd7bc(); // no-return
    *v1 = *(unsigned int *)sub_11ca788(v31);
    if (!a0->field_0xe8)
      sub_11bd7bc(); // no-return
    v57 = *(int8 *)(a0->field_0xe8 + 0x18);
    if (!v57)
      sub_11bd7bc(); // no-return
    v6 = *(uint1 *)(v57 + 0x5c) + 1;
    v33 = sub_d31d78(&v6,0);
    v3 = dat_1874568;
    v51 = *dat_1874568;
    if ((*(uint1 *)(v51 + 0x10a) & 1) && (!*(int4 *)(v51 + 0xbc)))
      sub_11a71d4(v51);
    v34 = sub_cd2a7c(0,v32,v33,0);
    v52 = **(unsigned long **)(*v3 + 0xa0);
    a0->field_0x108 = 1;
    a0->field_0xf0 = v34;
    a0->field_0xf8 = v58;
    a0->field_0x10c = v10 - v7;
    a0->field_0x100 = v52;
    a0->field_0x110 = v11 - (int4)v20;
    sub_6a09cc(a0,0);
    v35 = sub_8479ec(0,0);
    if (!v35)
      sub_11bd7bc(); // no-return
    v36 = sub_847c00(v35,0);
    if (!v36)
      sub_11bd7bc(); // no-return
    sub_91c68c(v36,0,0);
  }
}

// Function: sub_643c2c @ 0x643c2c
void sub_643c2c(void *a0,float4 *a1) // return-dupe
{
  int8 v1; // x0 | x20
  
  if (((char *)a0)[0x18])
    return;
  ((char *)a0)[0x18] = 1;
  v1 = sub_5cacfc(a0,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  *a1 = *(float4 *)(v1 + 0x44) + *a1;
}

// Function: sub_615a6c @ 0x615a6c
void sub_615a6c(void *a0) // return-dupe x3
{
  unsigned long v1; // x0 | x20
  int8 v2; // x0 | x20
  int8 v3; // x8
  int8 v4; // x20 | x8
  
  if (!(dat_195e263 & 1)) {
    sub_11951ec(*dat_1882288);
    dat_195e263 = 1;
  }
  v1 = sub_6abe9c(0,0);
  v3 = *dat_1899ba0;
  if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc)))
    sub_11a71d4(v3);
  if (!(sub_111e820(0,v1,0,0) & 1))
    return;
  v2 = sub_6abe9c(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  if (!sub_6abf78(v2,0))
    return;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  if (*(int4 *)(((int8 *)a0)[3] + 0xd8) > 0) {
    v4 = ((int8 *)a0)[3];
    if (!v4)
      sub_11bd7bc(); // no-return
    *(int4 *)(v4 + 0xd8) = *(int4 *)(v4 + 0xd8) + -1;
  }
}

// Function: sub_6165b8 @ 0x6165b8
void sub_6165b8(void *a0,int4 a1)
{
  int4 *v1; // x20
  
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v1 = (int4 *)(((int8 *)a0)[3] + 0xd8);
  *v1 = *v1 + a1;
}

