// Function: sub_69dbb0 @ 0x69dbb0
void sub_69dbb0(unsigned long a0)
{
  unsigned long v1; // x0
  
  v1 = sub_69d4c4(a0);
  sub_69dbc8(v1,(void *)v1); // tail-call
}

// Function: sub_69dbc8 @ 0x69dbc8
unsigned long sub_69dbc8(unsigned long a0,void *a1) // return-dupe
{
  int8 *v1; // ram 0x188ca78 | x20
  uint4 v2; // w0
  int8 v3; // x0
  unsigned long v4; // x0
  
  if (!(dat_195e73a & 1)) {
    sub_11951ec(*dat_18696f8);
    dat_195e73a = 1;
  }
  v2 = sub_69db2c();
  v1 = dat_188ca78;
  if (v2 & 1)
    return 0;
  v3 = *dat_188ca78;
  if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc))) {
    sub_11a71d4(v3);
    v3 = *v1;
  }
  if (*(char *)(*(int8 *)(v3 + 0xa0) + 6))
    return 0;
  if (!a1)
    sub_11bd7bc(); // no-return
  v4 = sub_838d80(a1,0); // tail-call
  return v4;
}

// Function: sub_69dc64 @ 0x69dc64
void sub_69dc64(void *a0)
{
  sub_69dc8c(a0,sub_69d4c4(a0)); // tail-call
}

// Function: sub_69dc8c @ 0x69dc8c
unsigned long sub_69dc8c(void *a0,void *a1)
{
  int8 *v1; // ram 0x188ca78 | x21
  uint4 v2; // w0
  unsigned int v3; // w0 | w20
  int8 v4; // x0 | x8
  unsigned long v5; // x0
  unsigned long v6; // x0
  
  if (!(dat_195e73b & 1)) {
    sub_11951ec(*dat_18a0240);
    dat_195e73b = 1;
  }
  v2 = sub_69db2c();
  v1 = dat_188ca78;
  if (v2 & 1)
    return 0;
  v4 = *dat_188ca78;
  if ((*(uint1 *)(v4 + 0x10a) & 1) && (!*(int4 *)(v4 + 0xbc))) {
    sub_11a71d4(v4);
    v4 = *v1;
  }
  if (*(char *)(*(int8 *)(v4 + 0xa0) + 6)) {
    if (!((int8 *)a0)[0x33])
      sub_11bd7bc(); // no-return
    v3 = sub_73c0e0(((int8 *)a0)[0x33],0);
    v4 = *v1;
    if ((*(uint1 *)(v4 + 0x10a) & 1) && (!*(int4 *)(v4 + 0xbc)))
      sub_11a71d4(v4);
    v5 = sub_69dd88(a1,v3); // tail-call
    return v5;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v6 = sub_838e20(a1,0); // tail-call
  return v6;
}

// Function: sub_69e044 @ 0x69e044
unsigned int sub_69e044(unsigned long a0,void *a1,int4 a2)
{
  int4 v1; // w0 | w19
  int4 v2; // w0 | w19
  int8 v3; // x0 | x20
  int8 v4; // x0 | x20
  int8 v5; // x0 | x8
  int8 v6; // x0 | x21
  int8 v7; // x0 | x21
  int8 v8; // x0 | x8
  float4 v9; // s0 | s8
  float4 v10; // s8
  
  if (!(dat_195e73e & 1)) {
    sub_11951ec(*dat_1885358);
    dat_195e73e = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  if (1 <= (int4)sub_838e20(a1,0)) { // branch-flip
    if (!a1)
      sub_11bd7bc(); // no-return
    v1 = sub_838e20(a1,0);
    v8 = *dat_18b2650;
    if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
      sub_11a71d4(v8);
    v3 = sub_7e9e94(0,0);
    if (!v3)
      sub_11bd7bc(); // no-return
    v4 = sub_7eaaa8(v3,0);
    if (!v4)
      sub_11bd7bc(); // no-return
    v9 = *(float4 *)(v4 + 0x38);
    v5 = *dat_1877020;
    if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc)))
      sub_11a71d4(v5);
    v9 = (float4)v1 * v9;
  }
  else {
    v8 = *dat_18b2650;
    if ((*(uint1 *)(v8 + 0x10a) & 1) && (!*(int4 *)(v8 + 0xbc)))
      sub_11a71d4(v8);
    v6 = sub_7e9e94(0,0);
    if (!v6)
      sub_11bd7bc(); // no-return
    v7 = sub_7eaaa8(v6,0);
    if (!v7)
      sub_11bd7bc(); // no-return
    v10 = *(float4 *)(v7 + 0x34);
    if (!a1)
      sub_11bd7bc(); // no-return
    v2 = sub_838d80(a1,0);
    v5 = *dat_1877020;
    if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc)))
      sub_11a71d4(v5);
    v9 = (1.0f / (float4)(a2 + 1)) * (v10 * (float4)v2);
  }
  return sub_ec0700(v9,0,0); // tail-call
}

// Function: sub_83a10c @ 0x83a10c
void sub_83a10c(void)
{
  int8 *v1; // ram 0x1857008 | x22
  int8 *v2; // ram 0x1859dd0 | x22
  unsigned long *v3; // ram 0x1859df8 | x22
  int8 *v4; // ram 0x185b3e0 | x20
  int8 *v5; // ram 0x185f550 | x20
  int8 *v6; // ram 0x1863568 | x22
  int8 *v7; // ram 0x186b370 | x22
  int8 *v8; // ram 0x1873770 | x22
  int8 *v9; // ram 0x18785c8 | x20
  int8 *v10; // ram 0x187ccf0 | x21
  int8 *v11; // ram 0x1881260 | x20
  int8 *v12; // ram 0x18822d8 | x20
  int8 *v13; // ram 0x1884348 | x21
  int8 *v14; // ram 0x1892328 | x20
  int8 *v15; // ram 0x189a5a8 | x22
  int8 *v16; // ram 0x189d300 | x20
  int8 *v17; // ram 0x189f190 | x20
  int8 *v18; // ram 0x18a4d48 | x22
  int8 *v19; // ram 0x18b00e0 | x20
  struct_2 *v20; // x0 | x19
  int8 v21; // x0
  int8 v22; // x0
  int8 v23; // x0
  int8 v24; // x0
  int8 v25; // x0
  int8 v26; // x0
  int8 v27; // x0
  int8 v28; // x0
  int8 v29; // x0
  struct_2 *v30; // x0 | x19
  int8 v31; // x0
  int8 v32; // x0
  int8 v33; // x0
  int8 v34; // x0
  int8 v35; // x0
  int8 v36; // x0
  int8 v37; // x0
  int8 v38; // x0
  int8 v39; // x0
  unsigned long v40; // x1
  unsigned long v41; // x1
  unsigned long v42; // x19
  unsigned long v43; // x19
  
  if (!(dat_195f568 & 1)) {
    sub_11951ec(*dat_1891588);
    dat_195f568 = 1;
  }
  v3 = dat_1859df8;
  v42 = *dat_1859df8;
  sub_118beac(v42);
  v20 = (struct_2 *)sub_11cf228(v42,9);
  v16 = dat_189d300;
  if (!v20)
    sub_11bd7bc(); // no-return
  v21 = *dat_189d300;
  if ((v21 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v21,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if (!v20->field_0x18)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x20 = *v16;
  v19 = dat_18b00e0;
  v22 = *dat_18b00e0;
  if ((v22 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v22,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 1)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x28 = *v19;
  v14 = dat_1892328;
  v23 = *dat_1892328;
  if ((v23 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v23,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 2)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x30 = *v14;
  v12 = dat_18822d8;
  v24 = *dat_18822d8;
  if ((v24 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v24,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 3)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x38 = *v12;
  v11 = dat_1881260;
  v25 = *dat_1881260;
  if ((v25 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v25,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 4)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x40 = *v11;
  v4 = dat_185b3e0;
  v26 = *dat_185b3e0;
  if ((v26 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v26,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 5)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x48 = *v4;
  v17 = dat_189f190;
  v27 = *dat_189f190;
  if ((v27 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v27,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 6)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x50 = *v17;
  v9 = dat_18785c8;
  v28 = *dat_18785c8;
  if ((v28 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v28,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 7)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x58 = *v9;
  v10 = dat_187ccf0;
  v29 = *dat_187ccf0;
  if ((v29 != 0) && (v40 = *(unsigned long *)(v20->field_0x0 + 0x30), !sub_11ca580(v29,v40)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v20->field_0x18 <= 8)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v20->field_0x60 = *v10;
  v13 = dat_1884348;
  **(struct_2 ***)(*dat_1884348 + 0xa0) = v20;
  v43 = *v3;
  sub_118beac(v43);
  v30 = (struct_2 *)sub_11cf228(v43,9);
  v15 = dat_189a5a8;
  if (!v30)
    sub_11bd7bc(); // no-return
  v31 = *dat_189a5a8;
  if ((v31 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v31,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if (!v30->field_0x18)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x20 = *v15;
  v8 = dat_1873770;
  v32 = *dat_1873770;
  if ((v32 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v32,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 1)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x28 = *v8;
  v6 = dat_1863568;
  v33 = *dat_1863568;
  if ((v33 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v33,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 2)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x30 = *v6;
  v7 = dat_186b370;
  v34 = *dat_186b370;
  if ((v34 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v34,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 3)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x38 = *v7;
  v2 = dat_1859dd0;
  v35 = *dat_1859dd0;
  if ((v35 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v35,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 4)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x40 = *v2;
  v18 = dat_18a4d48;
  v36 = *dat_18a4d48;
  if ((v36 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v36,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 5)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x48 = *v18;
  v1 = dat_1857008;
  v37 = *dat_1857008;
  if ((v37 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v37,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 6)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x50 = *v1;
  v38 = *v9;
  if ((v38 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v38,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 7)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x58 = *v9;
  v5 = dat_185f550;
  v39 = *dat_185f550;
  if ((v39 != 0) && (v41 = *(unsigned long *)(v30->field_0x0 + 0x30), !sub_11ca580(v39,v41)))
    sub_11bd6a0((void *)sub_11be4a0(),0); // no-return
  if ((uint4)v30->field_0x18 <= 8)
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  v30->field_0x60 = *v5;
  *(struct_2 **)(*(int8 *)(*v13 + 0xa0) + 8) = v30;
  *(char *)(*(int8 *)(*v13 + 0xa0) + 0x10) = 5;
}

// Function: sub_aaf8f4 @ 0xaaf8f4
void sub_aaf8f4(void)
{
  int8 *v1; // ram 0x1855dd8 | x20
  unsigned long *v2; // ram 0x1868fc0 | x23
  unsigned long *v3; // ram 0x186d300 | x20
  unsigned long *v4; // ram 0x188a6d8 | x23 | x24
  unsigned long *v5; // ram 0x18949c8 | x21
  unsigned long *v6; // ram 0x18a3ea8 | x22
  int8 v7; // x0 | x19
  int8 v8; // x0 | x19
  int8 v9; // x0 | x19
  int8 v10; // x0 | x19
  
  if (!(dat_1960905 & 1)) {
    sub_11951ec(*dat_18a4040);
    dat_1960905 = 1;
  }
  v7 = sub_11ca368(*dat_1877f00);
  sub_10c8678(v7,*dat_188a3b0);
  v3 = dat_186d300;
  if (!v7)
    sub_11bd7bc(); // no-return
  sub_10c96cc(v7,0,*dat_186d300);
  sub_10c96cc(v7,1,*v3);
  sub_10c96cc(v7,2,*v3);
  sub_10c96cc(v7,3,*v3);
  sub_10c96cc(v7,4,*v3);
  sub_10c96cc(v7,5,*v3);
  sub_10c96cc(v7,6,*dat_186d300);
  v1 = dat_1855dd8;
  **(int8 **)(*dat_1855dd8 + 0xa0) = v7;
  v5 = dat_18949c8;
  v8 = sub_11ca368(*dat_18949c8);
  v6 = dat_18a3ea8;
  sub_ff0a5c(v8,*dat_18a3ea8);
  v4 = dat_188a6d8;
  if (!v8)
    sub_11bd7bc(); // no-return
  sub_ff2cf4(v8,0,*dat_189d300,*dat_188a6d8);
  sub_ff2cf4(v8,1,*dat_18b00e0,*v4);
  sub_ff2cf4(v8,2,*dat_1892328,*v4);
  sub_ff2cf4(v8,3,*dat_18822d8,*v4);
  sub_ff2cf4(v8,4,*dat_1881260,*v4);
  sub_ff2cf4(v8,5,*dat_185b3e0,*v4);
  sub_ff2cf4(v8,6,*dat_189f190,*v4);
  v4 = dat_188a6d8;
  v2 = dat_1868fc0;
  sub_ff2cf4(v8,7,*dat_1868fc0,*dat_188a6d8);
  *(int8 *)(*(int8 *)(*v1 + 0xa0) + 8) = v8;
  v9 = sub_11ca368(*v5);
  sub_ff0a5c(v9,*v6);
  if (v9) {
    sub_ff2cf4(v9,0,*dat_189a5a8,*v4);
    sub_ff2cf4(v9,1,*dat_1873770,*v4);
    sub_ff2cf4(v9,2,*dat_1863568,*v4);
    sub_ff2cf4(v9,3,*dat_186b370,*v4);
    sub_ff2cf4(v9,4,*dat_1859dd0,*v4);
    sub_ff2cf4(v9,5,*dat_18a4d48,*v4);
    sub_ff2cf4(v9,6,*dat_1857008,*v4);
    sub_ff2cf4(v9,7,*v2,*v4);
    *(int8 *)(*(int8 *)(*v1 + 0xa0) + 0x10) = v9;
    v10 = sub_11ca368(*v5);
    sub_ff0a5c(v10,*v6);
    if (v10) {
      sub_ff2cf4(v10,0,*dat_187e8f0,*v4);
      sub_ff2cf4(v10,1,*dat_1866db0,*v4);
      sub_ff2cf4(v10,2,*dat_1873090,*v4);
      sub_ff2cf4(v10,3,*dat_189d7f0,*v4);
      sub_ff2cf4(v10,4,*dat_187bbb8,*v4);
      sub_ff2cf4(v10,5,*dat_18aaf48,*v4);
      sub_ff2cf4(v10,6,*dat_185acf0,*v4);
      sub_ff2cf4(v10,7,*v2,*v4);
      *(int8 *)(*(int8 *)(*v1 + 0xa0) + 0x18) = v10;
      return;
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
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

// Function: sub_618100 @ 0x618100
void sub_618100(void *a0)
{
  ((unsigned long *)a0)[7] = sub_618124();
}

// Function: sub_617d58 @ 0x617d58
bool sub_617d58(unsigned long a0,unsigned long a1)
{
  return sub_617c4c(a0,a1) != 0;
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

// Function: sub_60cf78 @ 0x60cf78
int8 sub_60cf78(void *a0)
{
  unsigned long v1; // x0 | x21
  int8 v2; // x0 | x20
  int8 v3; // x20
  unsigned long v4; // x22
  
  if (!(dat_195e272 & 1)) {
    sub_11951ec(*dat_18904b0);
    dat_195e272 = 1;
  }
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  v3 = *(int8 *)(((int8 *)a0)[3] + 0x2a8);
  v4 = *dat_185c438;
  v1 = sub_11ca368(*dat_189bef0);
  sub_e704e4(v1,a0,v4,*dat_18681f0);
  if (!v3)
    sub_11bd7bc(); // no-return
  v2 = sub_10adde0(v3,v1,*dat_1880fb0);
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

// Function: sub_67341c @ 0x67341c
bool sub_67341c(void)
{
  int4 v1; // w20
  int8 v2; // x0 | x19
  int8 v3; // x0 | x19
  int8 v4; // x0 | x20
  int8 v5; // x0 | x20
  
  v2 = sub_854be4(0,0);
  if (!v2)
    sub_11bd7bc(); // no-return
  v3 = sub_854c88(v2,0);
  v4 = sub_6abe9c(0,0);
  if (!v4)
    sub_11bd7bc(); // no-return
  v5 = sub_6abf78(v4,0);
  if (!v5)
    sub_11bd7bc(); // no-return
  v1 = *(int4 *)(v5 + 100);
  if (!v3)
    sub_11bd7bc(); // no-return
  return (int4)sub_611230(v3,0) < v1;
}

