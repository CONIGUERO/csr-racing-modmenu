// Function: sub_6af554 @ 0x6af554
void sub_6af554(void *a0,struct_2 *a1)
{
  code *v1; // pc | x8
  unsigned long v2; // x1
  int4 v3; // w24
  int4 v4; // w24
  int4 v5; // w23
  int4 v6; // w23
  int8 *v7; // ram 0x18587f0 | x25
  int8 *v8; // ram 0x1874568 | x24
  int8 *v9; // ram 0x187b240 | x26
  int4 v10; // w0 | w22
  int4 v11; // w0 | w22
  int8 v12; // x0 | x21
  int8 v13; // x0 | x21
  int8 v14; // x0
  int8 v15; // x0
  int8 v16; // x0 | x22
  int8 v17; // x0 | x22
  unsigned long v18; // x0 | x23
  int8 v19; // x0 | x21
  unsigned long v20; // x0 | x23
  int8 *v21; // x0 | x21
  unsigned long *v22; // x0
  int8 *v23; // x0 | x21
  unsigned long *v24; // x0
  unsigned long *v25; // x0
  int8 v26; // x0 | x22
  int8 v27; // x0
  unsigned long *v28; // x0
  int8 v29; // x8
  int8 v30; // x8
  int8 v31; // x8
  uint4 *v32; // x10
  int4 *v33; // x10
  uint4 *v34; // x10
  uint4 *v35; // x10
  uint8 v36; // x11
  uint8 v37; // x11
  uint8 v38; // x11
  uint8 v39; // x11
  int8 v40; // x20
  int8 v41; // x22 | x23
  unsigned long v42; // x23
  
  if (!(dat_195e7d8 & 1)) {
    sub_11951ec(*dat_187ebf0);
    dat_195e7d8 = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v40 = a1->field_0x20;
  v12 = sub_63b678(0,0);
  if (!v12)
    sub_11bd7bc(); // no-return
  v13 = sub_63b724(v12,v40,0);
  if (!v13)
    return;
  if (!a1)
    sub_11bd7bc(); // no-return
  if (a1->field_0x10 == 1) {
    v41 = ((int8 *)a0)[9];
    if (!v41)
      sub_11bd7bc(); // no-return
    v3 = *(int4 *)(v41 + 0x5c);
    v10 = sub_5b6400(v13,0);
    *(int4 *)(v41 + 0x5c) = v10 + v3 + sub_5b6410(v13,0);
    v41 = ((int8 *)a0)[9];
    if (!v41)
      sub_11bd7bc(); // no-return
    v4 = *(int4 *)(v41 + 0x60);
    v11 = sub_5b6420(v13,0);
    *(int4 *)(v41 + 0x60) = v11 + v4 + sub_5b6430(v13,0);
    v41 = ((int8 *)a0)[9];
    if (!v41)
      sub_11bd7bc(); // no-return
    v5 = *(int4 *)(v41 + 100);
    *(int4 *)(v41 + 100) = sub_5b6440(v13,0) + v5;
    v41 = ((int8 *)a0)[9];
    if (!v41)
      sub_11bd7bc(); // no-return
    v6 = *(int4 *)(v41 + 0x68);
    *(int4 *)(v41 + 0x68) = sub_5b6450(v13,0) + v6;
  }
  if (1 <= (int4)sub_5b6450(v13,0)) {
    v14 = *dat_185cbe8;
    if ((*(uint1 *)(v14 + 0x10a) & 1) && (!*(int4 *)(v14 + 0xbc)))
      sub_11a71d4(v14);
    sub_85153c(0,0,0);
  }
  v15 = *dat_18b2650;
  if ((*(uint1 *)(v15 + 0x10a) & 1) && (!*(int4 *)(v15 + 0xbc)))
    sub_11a71d4(v15);
  v16 = sub_7e9e94(0,0);
  if (!v16)
    sub_11bd7bc(); // no-return
  v17 = sub_7e9dfc(v16,0);
  if (!v17)
    sub_11bd7bc(); // no-return
  v18 = sub_5e869c(v17,0);
  v8 = dat_1874568;
  v29 = *dat_1874568;
  if ((*(uint1 *)(v29 + 0x10a) & 1) && (!*(int4 *)(v29 + 0xbc)))
    sub_11a71d4(v29);
  if (!(sub_cdac3c(0,v18,0) & 1)) {
    v19 = sub_5b63e0(v13,0);
    if (!v17)
      sub_11bd7bc(); // no-return
    v20 = sub_5e869c(v17,0);
    if (!v19)
      sub_11bd7bc(); // no-return
    if (sub_cdac20(v19,v20,0) & 1)
      sub_6a9918();
  }
  if (!v17)
    sub_11bd7bc(); // no-return
  v21 = (int8 *)sub_5e8874(v17,0);
  if (!v21)
    sub_11bd7bc(); // no-return
  v30 = *v21;
  if (*(uint2 *)(v30 + 0x102)) {
    v36 = 0;
    v32 = (uint4 *)(*(int8 *)(v30 + 0x98) + 8);
    do {
      if (*(int8 *)&v32[-2] == *dat_18575d8) {
        v22 = (unsigned long *)(v30 + *v32 * 0x10UL + 0x110);
        goto label_6af85c;
      }
      v36 += 1;
      v32 = &v32[4];
    } while (v36 < *(uint2 *)(v30 + 0x102));
  }
  v22 = (unsigned long *)sub_118e4b4(v21,*dat_18575d8,0);
label_6af85c:
  v23 = (int8 *)(*(code *)*v22)(v21,v22[1]);
  v9 = dat_187b240;
  v7 = dat_18587f0;
  while( true ) {
    if (!v23)
      sub_11bd7bc(); // no-return
    v31 = *v23;
    if (*(uint2 *)(v31 + 0x102)) {
      v37 = 0;
      v33 = (int4 *)(*(int8 *)(v31 + 0x98) + 8);
      do {
        if (*(int8 *)&v33[-2] == *v7) {
          v24 = (unsigned long *)(v31 + (*v33 + 1U) * 0x10UL + 0x110);
          goto label_6af8dc;
        }
        v37 += 1;
        v33 = &v33[4];
      } while (v37 < *(uint2 *)(v31 + 0x102));
    }
    v24 = (unsigned long *)sub_118e4b4(v23,*v7,1);
label_6af8dc:
    v1 = (code *)*v24;
    v2 = v24[1];
    if (!((*v1)(v23,v2) & 1)) {
      if (!v23) {
        sub_6ad418(a0); // return-dupe, tail-call
        return;
      }
      v31 = *v23;
      if (!*(uint2 *)(v31 + 0x102)) goto label_6afa24;
      v39 = 0;
      v35 = (uint4 *)(*(int8 *)(v31 + 0x98) + 8);
      goto label_6afa08;
    }
    if (!v23)
      sub_11bd7bc(); // no-return
    v31 = *v23;
    if (*(uint2 *)(v31 + 0x102)) {
      v38 = 0;
      v34 = (uint4 *)(*(int8 *)(v31 + 0x98) + 8);
      do {
        if (*(int8 *)&v34[-2] == *v9) {
          v25 = (unsigned long *)(v31 + *v34 * 0x10UL + 0x110);
          goto label_6af94c;
        }
        v38 += 1;
        v34 = &v34[4];
      } while (v38 < *(uint2 *)(v31 + 0x102));
    }
    v25 = (unsigned long *)sub_118e4b4(v23,*v9,0);
label_6af94c:
    v26 = (*(code *)*v25)(v23,v25[1]);
    if (v26) {
      v27 = *v8;
      v42 = *(unsigned long *)(v26 + 0x20);
      if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc)))
        sub_11a71d4(v27);
      if (!(sub_cdac3c(0,v42,0) & 1)) {
        v42 = *(unsigned long *)(v26 + 0x20);
        if (!v40)
          sub_11bd7bc(); // no-return
        if (sub_cdac20(v40,v42,0) & 1)
          sub_643400(v26,0);
      }
    }
  }
  while( true ) {
    v39 += 1;
    v35 = &v35[4];
    if (*(uint2 *)(v31 + 0x102) <= v39) break;
label_6afa08:
    if (*(int8 *)&v35[-2] == *dat_187d848) {
      v28 = (unsigned long *)(v31 + *v35 * 0x10UL + 0x110);
      goto label_6afa40;
    }
  }
label_6afa24:
  v28 = (unsigned long *)sub_118e4b4(v23,*dat_187d848,0);
label_6afa40:
  (*(code *)*v28)(v23,v28[1]);
  sub_6ad418(a0);
  return;
}

// Function: sub_6aeb44 @ 0x6aeb44
void sub_6aeb44(void *a0,int8 a1) // return-dupe x2
{
  int4 v1; // w27
  int4 v2; // w27
  int8 *v3; // ram 0x1874568 | x28
  int4 v4; // w0 | w21
  int4 v5; // w0 | w22
  unsigned int v6; // w0 | w23
  unsigned int v7; // w0 | w26
  unsigned int v8; // w0 | w26
  int8 v9; // x0 | x24
  int8 v10; // x0 | x25
  unsigned long v11; // x0 | x24
  unsigned long v12; // x0 | x26
  unsigned long v13; // x0 | x27
  unsigned long v14; // x0 | x26
  unsigned long v15; // x0 | x26
  unsigned long v16; // x0 | x25
  unsigned long v17; // x0 | x21
  int8 v18; // x0 | x21
  unsigned long v19; // x0 | x21
  unsigned long v20; // x0 | x19
  unsigned long v21; // x0 | x19
  int8 *v22; // x0 | x19
  unsigned long v23; // x1
  unsigned long v24; // x1
  unsigned long v25; // x1
  unsigned long v26; // x2
  int8 v27; // x0 | x8
  int8 v28; // x8
  int8 v29; // x8
  int8 v30; // x8
  int8 v31; // x8
  unsigned long v32; // x0 | x20
  
  if (!(dat_195e7d6 & 1)) {
    sub_11951ec(*dat_1898140);
    dat_195e7d6 = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v23 = *dat_186ff50;
  v4 = sub_aacbb8(0,sub_a4e428(a1,v23,0),0,0);
  if (!a1)
    sub_11bd7bc(); // no-return
  v24 = *dat_1897050;
  v5 = sub_aacbb8(0,sub_a4e428(a1,v24,0),0,0);
  if (!a1)
    sub_11bd7bc(); // no-return
  v25 = *dat_18816d0;
  v6 = sub_aacbb8(0,sub_a4e428(a1,v25,0),0,0);
  v3 = dat_1874568;
  v27 = *dat_1874568;
  if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc))) {
    sub_11a71d4(v27);
    v27 = *v3;
  }
  v32 = **(unsigned long **)(v27 + 0xa0);
  v9 = sub_854be4(0,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  v10 = sub_854c88(v9,0);
  v28 = *dat_186dec0;
  if ((*(uint1 *)(v28 + 0x10a) & 1) && (!*(int4 *)(v28 + 0xbc)))
    sub_11a71d4(v28);
  v11 = sub_753780(0,*dat_187edb8,0);
  if (!((int8 *)a0)[9])
    sub_11bd7bc(); // no-return
  if (v4 < *(int4 *)(((int8 *)a0)[9] + 0x5c)) {
    if (!((int8 *)a0)[9])
      sub_11bd7bc(); // no-return
    v1 = *(int4 *)(((int8 *)a0)[9] + 0x5c);
    if (!v10)
      sub_11bd7bc(); // no-return
    v7 = sub_614de4(v10,0);
    v29 = *dat_187b618;
    if ((*(uint1 *)(v29 + 0x10a) & 1) && (!*(int4 *)(v29 + 0xbc)))
      sub_11a71d4(v29);
    v12 = sub_5bbd94(0,v7,0);
    if (!v10)
      sub_11bd7bc(); // no-return
    v13 = sub_5bbd94(0,(v4 - v1) + sub_614de4(v10,0),0);
    v27 = *v3;
    if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc)))
      sub_11a71d4(v27);
    v32 = sub_cd2a7c(0,v32,sub_cdc0c4(0,v11,v12,v13,0),0);
  }
  if (!((int8 *)a0)[9])
    sub_11bd7bc(); // no-return
  if (v5 < *(int4 *)(((int8 *)a0)[9] + 0x60)) {
    if (!((int8 *)a0)[9])
      sub_11bd7bc(); // no-return
    v27 = *v3;
    v2 = *(int4 *)(((int8 *)a0)[9] + 0x60);
    if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc))) {
      sub_11a71d4(v27);
      v27 = *v3;
    }
    v26 = **(unsigned long **)(v27 + 0xa0);
    if (sub_ccfe20(0,v32,v26,0) & 1) {
      v14 = sub_d29fb0(0,0);
      v27 = *v3;
      if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc)))
        sub_11a71d4(v27);
      v32 = sub_cd2a7c(0,v32,v14,0);
    }
    if (!v10)
      sub_11bd7bc(); // no-return
    v8 = sub_614f18(v10,0);
    v29 = *dat_187b618;
    if ((*(uint1 *)(v29 + 0x10a) & 1) && (!*(int4 *)(v29 + 0xbc)))
      sub_11a71d4(v29);
    v15 = sub_5bc2b0(0,v8,0);
    if (!v10)
      sub_11bd7bc(); // no-return
    v16 = sub_5bc2b0(0,(v5 - v2) + sub_614f18(v10,0),0);
    v27 = *v3;
    if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc)))
      sub_11a71d4(v27);
    v32 = sub_cd2a7c(0,v32,sub_cdc0c4(0,v11,v15,v16,0),0);
  }
  if (!((int8 *)a0)[9])
    sub_11bd7bc(); // no-return
  *(int4 *)(((int8 *)a0)[9] + 0x5c) = v4;
  if (((int8 *)a0)[9]) {
    *(int4 *)(((int8 *)a0)[9] + 0x60) = v5;
    if (!((int8 *)a0)[9])
      sub_11bd7bc(); // no-return
    *(unsigned int *)(((int8 *)a0)[9] + 100) = v6;
    sub_6ad418(a0);
    v27 = *v3;
    if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc))) {
      sub_11a71d4(v27);
      v27 = *v3;
    }
    v26 = **(unsigned long **)(v27 + 0xa0);
    if (!(sub_ccfe20(0,v32,v26,0) & 1))
      return;
    v17 = sub_705974(0,0);
    v30 = *dat_1899ba0;
    if ((*(uint1 *)(v30 + 0x10a) & 1) && (!*(int4 *)(v30 + 0xbc)))
      sub_11a71d4(v30);
    if (!(sub_111e820(0,v17,0,0) & 1))
      return;
    v18 = sub_705974(0,0);
    if (!v18)
      sub_11bd7bc(); // no-return
    if (sub_7059c4(v18,0))
      return;
    v19 = sub_d29fb0(0,0);
    v27 = *v3;
    if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc)))
      sub_11a71d4(v27);
    v20 = sub_cd2a7c(0,v32,v19,0);
    if (!((int8 *)a0)[9])
      sub_11bd7bc(); // no-return
    v21 = sub_cd2a7c(0,v20,*(unsigned long *)(((int8 *)a0)[9] + 0x10),0);
    v31 = *dat_1862bf8;
    if ((*(uint1 *)(v31 + 0x10a) & 1) && (!*(int4 *)(v31 + 0xbc)))
      sub_11a71d4(v31);
    sub_7b07a8(0,v21,0);
    v22 = (int8 *)sub_5b53a8(0,0);
    if (v22) {
      (**(code **)(*v22 + 0x1c0))(v22,0x16,*(unsigned long *)(*v22 + 0x1c8)); // jump-as-call
      return;
    }
    sub_11bd7bc(); // no-return
  }
  sub_11bd7bc(); // no-return
}

// Function: sub_6af108 @ 0x6af108
void sub_6af108(unsigned long a0,int8 a1) // return-dupe x2
{
  code *v1; // pc | x8
  unsigned long v2; // x1
  int8 *v3; // ram 0x18587f0 | x23
  int8 *v4; // ram 0x187b240 | x24
  int8 *v5; // ram 0x18b2650 | x22
  int4 v6; // w0 | w20
  int8 v7; // x0 | x19
  uint8 v8; // x0
  int8 v9; // x0
  int8 v10; // x0
  int8 v11; // x0 | x21
  int8 v12; // x0 | x21
  unsigned long v13; // x0 | x20
  int8 v14; // x0
  int8 v15; // x0 | x20
  int8 v16; // x0 | x20
  int8 *v17; // x0 | x20
  unsigned long *v18; // x0
  int8 *v19; // x0 | x20
  unsigned long *v20; // x0
  unsigned long *v21; // x0
  int8 v22; // x0 | x21
  unsigned long *v23; // x0
  unsigned long v24; // x1
  int8 v25; // x8
  int8 v26; // x8
  uint4 *v27; // x10
  int4 *v28; // x10
  uint4 *v29; // x10
  uint4 *v30; // x10
  uint8 v31; // x11
  uint8 v32; // x11
  uint8 v33; // x11
  uint8 v34; // x11
  unsigned long v35; // x22
  
  if (!(dat_195e7d7 & 1)) {
    sub_11951ec(*dat_1889de8);
    dat_195e7d7 = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v24 = *dat_18aceb8;
  v6 = sub_aacbb8(0,sub_a4e428(a1,v24,0),0,0);
  if (!a1)
    sub_11bd7bc(); // no-return
  v7 = sub_a4e428(a1,*dat_188e418,0);
  if (!v7)
    sub_11bd7bc(); // no-return
  v8 = sub_cdac20(v7,*dat_188b0f8,0);
  if ((!v6) && (v8 & 1)) {
    v9 = *dat_185cbe8;
    if ((*(uint1 *)(v9 + 0x10a) & 1) && (!*(int4 *)(v9 + 0xbc)))
      sub_11a71d4(v9);
    sub_851e7c(0,0);
  }
  v5 = dat_18b2650;
  v10 = *dat_18b2650;
  if ((*(uint1 *)(v10 + 0x10a) & 1) && (!*(int4 *)(v10 + 0xbc)))
    sub_11a71d4(v10);
  v11 = sub_7e9e94(0,0);
  if (!v11)
    sub_11bd7bc(); // no-return
  v12 = sub_7e9dfc(v11,0);
  if (v6)
    return;
  if (!v12)
    sub_11bd7bc(); // no-return
  v13 = sub_5e869c(v12,0);
  if (!v7)
    sub_11bd7bc(); // no-return
  if (sub_cdac20(v7,v13,0) & 1)
    sub_6aa1f8();
  v14 = *v5;
  if ((*(uint1 *)(v14 + 0x10a) & 1) && (!*(int4 *)(v14 + 0xbc)))
    sub_11a71d4(v14);
  v15 = sub_7e9e94(0,0);
  if (!v15)
    sub_11bd7bc(); // no-return
  v16 = sub_7e9dfc(v15,0);
  if (!v16)
    sub_11bd7bc(); // no-return
  v17 = (int8 *)sub_5e8874(v16,0);
  if (!v17)
    sub_11bd7bc(); // no-return
  v25 = *v17;
  if (*(uint2 *)(v25 + 0x102)) {
    v31 = 0;
    v27 = (uint4 *)(*(int8 *)(v25 + 0x98) + 8);
    do {
      if (*(int8 *)&v27[-2] == *dat_18575d8) {
        v18 = (unsigned long *)(v25 + *v27 * 0x10UL + 0x110);
        goto label_6af334;
      }
      v31 += 1;
      v27 = &v27[4];
    } while (v31 < *(uint2 *)(v25 + 0x102));
  }
  v18 = (unsigned long *)sub_118e4b4(v17,*dat_18575d8,0);
label_6af334:
  v19 = (int8 *)(*(code *)*v18)(v17,v18[1]);
  v4 = dat_187b240;
  v3 = dat_18587f0;
  while( true ) {
    if (!v19)
      sub_11bd7bc(); // no-return
    v26 = *v19;
    if (*(uint2 *)(v26 + 0x102)) {
      v32 = 0;
      v28 = (int4 *)(*(int8 *)(v26 + 0x98) + 8);
      do {
        if (*(int8 *)&v28[-2] == *v3) {
          v20 = (unsigned long *)(v26 + (*v28 + 1U) * 0x10UL + 0x110);
          goto label_6af3b4;
        }
        v32 += 1;
        v28 = &v28[4];
      } while (v32 < *(uint2 *)(v26 + 0x102));
    }
    v20 = (unsigned long *)sub_118e4b4(v19,*v3,1);
label_6af3b4:
    v1 = (code *)*v20;
    v2 = v20[1];
    if (!((*v1)(v19,v2) & 1)) {
      if (!v19)
        return;
      v26 = *v19;
      if (!*(uint2 *)(v26 + 0x102)) {
        v23 = (unsigned long *)sub_118e4b4(v19,*dat_187d848,0); // return-dupe
        (*(code *)*v23)(v19,v23[1]); // return-dupe
        return;
      }
      v34 = 0;
      v30 = (uint4 *)(*(int8 *)(v26 + 0x98) + 8);
      goto label_6af4c8;
    }
    if (!v19)
      sub_11bd7bc(); // no-return
    v26 = *v19;
    if (*(uint2 *)(v26 + 0x102)) {
      v33 = 0;
      v29 = (uint4 *)(*(int8 *)(v26 + 0x98) + 8);
      do {
        if (*(int8 *)&v29[-2] == *v4) {
          v21 = (unsigned long *)(v26 + *v29 * 0x10UL + 0x110);
          goto label_6af424;
        }
        v33 += 1;
        v29 = &v29[4];
      } while (v33 < *(uint2 *)(v26 + 0x102));
    }
    v21 = (unsigned long *)sub_118e4b4(v19,*v4,0);
label_6af424:
    v22 = (*(code *)*v21)(v19,v21[1]);
    if (!v22)
      sub_11bd7bc(); // no-return
    v35 = *(unsigned long *)(v22 + 0x20);
    if (!v7)
      sub_11bd7bc(); // no-return
    if (sub_cdac20(v7,v35,0) & 1) {
      if (!v22)
        sub_11bd7bc(); // no-return
      if (sub_6434d8(v22,0) & 1) {
        if (!v22)
          sub_11bd7bc(); // no-return
        sub_643590(v22,0);
      }
    }
  }
  while( true ) {
    v34 += 1;
    v30 = &v30[4];
    if (*(uint2 *)(v26 + 0x102) <= v34) break;
label_6af4c8:
    if (*(int8 *)&v30[-2] == *dat_187d848) {
      v23 = (unsigned long *)(v26 + *v30 * 0x10UL + 0x110);
      (*(code *)*v23)(v19,v23[1]);
      return;
    }
  }
  v23 = (unsigned long *)sub_118e4b4(v19,*dat_187d848,0);
  (*(code *)*v23)(v19,v23[1]);
  return;
}

// Function: sub_6abf78 @ 0x6abf78
unsigned long sub_6abf78(void *a0)
{
  return ((unsigned long *)a0)[9];
}

// Function: sub_11e8f90 @ 0x11e8f90
void sub_11e8f90(struct_3 *a0)
{
  int8 *v1; // ram 0x1874568 | x20
  unsigned long v2; // stack - 0x30 | x8
  int8 v3; // x0
  int8 v4; // x0
  unsigned long v5; // x8
  unsigned __int128 v6; // x1:x0
  unsigned long v7; // stack - 0x28 | x9
  
  if (!(dat_1967800 & 1)) {
    sub_11951ec(*dat_189b300);
    dat_1967800 = 1;
  }
  v1 = dat_1874568;
  v3 = *dat_1874568;
  if ((*(uint1 *)(v3 + 0x10a) & 1) && (!*(int4 *)(v3 + 0xbc))) {
    sub_11a71d4(v3);
    v3 = *v1;
  }
  a0->field_0x78 = **(unsigned long **)(v3 + 0xa0);
  a0->field_0x80 = **(unsigned long **)(*v1 + 0xa0);
  sub_ce1f90(a0,0);
  a0->field_0x10 = **(unsigned long **)(*v1 + 0xa0);
  v5 = **(unsigned long **)(*v1 + 0xa0);
  a0->field_0x20 = 0;
  a0->field_0x5c = 0;
  a0->field_0x60 = 0;
  a0->field_0x64 = 0;
  a0->field_0x18 = v5;
  a0->field_0x70 = **(unsigned long **)(*v1 + 0xa0);
  a0->field_0x28 = **(unsigned long **)(*v1 + 0xa0);
  a0->field_0x30 = **(unsigned long **)(*v1 + 0xa0);
  sub_11e912c(a0);
  a0->field_0xa0 = **(unsigned long **)(*v1 + 0xa0);
  v2 = 0;
  v7 = 0;
  sub_df7d04(&v2,0,0);
  a0->field_0x48 = v2;
  a0->field_0x50 = v7;
  v4 = *dat_188d680;
  if ((*(uint1 *)(v4 + 0x10a) & 1) && (!*(int4 *)(v4 + 0xbc)))
    sub_11a71d4(v4);
  v6 = sub_aae93c(0,0);
  a0->field_0x38 = SUB168(v6,0);
  a0->field_0x40 = SUB168(v6,8);
  a0->field_0xe0 = 0;
  a0->field_0xa8 = 1;
  a0->field_0x58 = 0;
  a0->field_0x59 = 0;
  a0->field_0xb0 = **(unsigned long **)(*v1 + 0xa0);
  a0->field_0xb8 = **(unsigned long **)(*v1 + 0xa0);
  v5 = **(unsigned long **)(*v1 + 0xa0);
  a0->field_0xc8 = 0;
  a0->field_0xc0 = v5;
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
  v5 = sub_6abf78((void *)v4,0);
  if (!v5)
    sub_11bd7bc(); // no-return
  v1 = *(int4 *)(v5 + 100);
  if (!v3)
    sub_11bd7bc(); // no-return
  return (int4)sub_611230(v3,0) < v1;
}

// Function: sub_673890 @ 0x673890
unsigned long sub_673890(unsigned long a0,unsigned int *a1)
{
  int4 v1; // w23
  unsigned long *v2; // ram 0x1858cc0 | x27
  int8 *v3; // ram 0x185fd28 | x21
  unsigned long *v4; // ram 0x18774f0 | x28
  unsigned long *v5; // ram 0x1877a70 | x25
  unsigned long *v6; // ram 0x1892830 | x24
  unsigned long *v7; // ram 0x18b1c30 | x26
  unsigned long v8; // d0 | stack - 0x98
  unsigned long v9; // d0 | stack - 0x80 | stack - 0x98
  unsigned long v10; // stack - 0x68 | x0
  unsigned int v11; // w0 | w21
  unsigned int v12; // w0 | w22
  int8 v13; // x0 | x20
  int8 v14; // x0 | x20
  int8 v15; // x0 | x23
  int8 v16; // x0 | x23
  int8 v17; // x0 | x23
  int8 v18; // x0 | x22
  int8 v19; // x0 | x22
  unsigned long v20; // x1
  unsigned long v21; // x2
  int8 v22; // x8
  unsigned long v23; // q0 | stack - 0x90
  unsigned long v24; // stack - 0x88 | x8
  unsigned long v25; // q0 | stack - 0x78 | stack - 0x90
  unsigned long v26; // stack - 0x70 | stack - 0x88 | x8
  
  if (!(dat_195e5c8 & 1)) {
    sub_11951ec(*dat_1887908);
    dat_195e5c8 = 1;
  }
  v26 = 0;
  v10 = 0;
  v9 = 0;
  v25 = 0;
  v13 = sub_854be4(0,0);
  if (!v13)
    sub_11bd7bc(); // no-return
  v14 = sub_854c88(v13,0);
  v3 = dat_185fd28;
  v22 = *dat_185fd28;
  if ((*(uint1 *)(v22 + 0x10a) & 1) && (!*(int4 *)(v22 + 0xbc))) {
    sub_11a71d4(v22);
    v22 = *v3;
  }
  if (!**(int8 **)(v22 + 0xa0))
    sub_11bd7bc(); // no-return
  sub_fe8e4c(&v8,**(int8 **)(v22 + 0xa0),*dat_18b1fb0);
  v7 = dat_18b1c30;
  v6 = dat_1892830;
  v5 = dat_1877a70;
  v4 = dat_18774f0;
  v2 = dat_1858cc0;
  v26 = v24;
  v25 = v23;
  v9 = v8;
  while( true ) {
    do {
      v20 = *v6;
      if (!(sub_c053e0(&v9,v20) & 1)) {
        sub_c05680(&v9,*dat_1887460);
        return 0;
      }
      v10 = sub_c05618(&v9,*v5);
      v11 = sub_eef478(&v10,*v7);
      v12 = sub_eef490(&v10,*v2);
      if (!v14)
        sub_11bd7bc(); // no-return
    } while (sub_6115e4(v14,v11,0) == 2);
    if (!v14)
      sub_11bd7bc(); // no-return
    if (sub_6115e4(v14,v11,0) == 1) {
      v15 = sub_6abe9c(0,0);
      if (!v15)
        sub_11bd7bc(); // no-return
      v16 = sub_6abf78((void *)v15,0);
      if (!v16)
        sub_11bd7bc(); // no-return
      v1 = *(int4 *)(v16 + 100);
      if (!v14)
        sub_11bd7bc(); // no-return
      if (v1 <= (int4)sub_611230(v14,0)) {
        v18 = sub_6abe9c(0,0);
        if (!v18)
          sub_11bd7bc(); // no-return
        v19 = sub_6abf78((void *)v18,0);
        if (!v19)
          sub_11bd7bc(); // no-return
        if (!v14)
          sub_11bd7bc(); // no-return
        sub_611204(v14,*(unsigned int *)(v19 + 100),0);
        if (!v14)
          sub_11bd7bc(); // no-return
        sub_61168c(v14,v11,2,0);
        continue;
      }
    }
    if (!v14)
      sub_11bd7bc(); // no-return
    v17 = sub_611edc(v14,0);
    if (!v17)
      sub_11bd7bc(); // no-return
    v21 = *v4;
    if (sub_10aabd8(v17,v12,v21) & 1) {
      *a1 = v11;
      sub_c05680(&v9,*dat_1887460);
      return 1;
    }
  }
}

// Function: sub_674278 @ 0x674278
void sub_674278(unsigned long a0,uint8 a1,int8 a2)
{
  int4 v1; // w22
  int8 *v2; // ram 0x18555d0 | x22
  int8 *v3; // ram 0x185a710 | x20
  int8 *v4; // ram 0x1895f80 | x23
  unsigned int v5; // w0 | w21
  int8 v6; // x0 | x21
  int8 v7; // x0 | x21
  int8 v8; // x0 | x21
  int8 v9; // x0 | x21
  int8 v10; // x0 | x21
  int8 v11; // x0 | x21
  int8 v12; // x0 | x21
  int8 v13; // x0 | x21
  uint8 v14; // x0
  int8 v15; // x0
  int8 v16; // x0 | x21
  unsigned long v17; // x0 | x21
  unsigned long v18; // x0 | x22
  int8 v19; // x0 | x20
  int8 v20; // x0 | x20
  int8 v21; // x0 | x21
  int8 v22; // x0 | x20
  int8 v23; // x0 | x20
  int8 v24; // x0 | x20
  int8 v25; // x0 | x19
  void *v26; // x0 | x19
  unsigned long v27; // x2
  int8 v28; // x8
  int8 v29; // x8
  uint4 v30; // w20
  int8 v31; // x20
  unsigned long v32; // x21
  
  if (!(dat_195e5cc & 1)) {
    sub_11951ec(*dat_1870590);
    dat_195e5cc = 1;
  }
  v6 = sub_854be4(0,0);
  if (!v6)
    sub_11bd7bc(); // no-return
  v7 = sub_854c88(v6,0);
  v2 = dat_18555d0;
  v28 = *dat_18555d0;
  if ((*(uint1 *)(v28 + 0x10a) & 1) && (!*(int4 *)(v28 + 0xbc))) {
    sub_11a71d4(v28);
    v28 = *v2;
  }
  if (!v7)
    sub_11bd7bc(); // no-return
  sub_61168c(v7,**(unsigned int **)(v28 + 0xa0),2,0);
  v8 = sub_6abe9c(0,0);
  if (!v8)
    sub_11bd7bc(); // no-return
  v9 = sub_6abf78((void *)v8,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  v1 = *(int4 *)(v9 + 100);
  v10 = sub_854be4(0,0);
  if (!v10)
    sub_11bd7bc(); // no-return
  v11 = sub_854c88(v10,0);
  if (!v11)
    sub_11bd7bc(); // no-return
  if ((int4)sub_611230(v11,0) < v1) {
    v12 = sub_854be4(0,0);
    if (!v12)
      sub_11bd7bc(); // no-return
    v13 = sub_854c88(v12,0);
    if (!v13)
      sub_11bd7bc(); // no-return
    sub_611204(v13,sub_611230(v13,0) + 1,0);
  }
  if (a1 & 1) {
    if (!a2)
      sub_11bd7bc(); // no-return
    v14 = sub_8a1310(a2,0);
    v3 = dat_185a710;
    if (v14 & 1) { // branch-flip
      v15 = *dat_185a710;
      if ((*(uint1 *)(v15 + 0x10a) & 1) && (!*(int4 *)(v15 + 0xbc))) {
        sub_11a71d4(v15);
        v15 = *v3;
      }
      v31 = **(int8 **)(v15 + 0xa0);
      if (!**(int8 **)(*dat_1895f80 + 0xa0))
        sub_11bd7bc(); // no-return
      v16 = sub_8a716c(**(int8 **)(*dat_1895f80 + 0xa0),0);
      if (!v16)
        sub_11bd7bc(); // no-return
      v32 = *(unsigned long *)(v16 + 0x10);
      if (!v31)
        sub_11bd7bc(); // no-return
      v27 = *dat_18a4a40;
      v30 = ~sub_10adc70(v31,v32,v27) & 1;
    }
    else {
      v30 = 0;
    }
    v4 = dat_1895f80;
    if (!**(int8 **)(*dat_1895f80 + 0xa0))
      sub_11bd7bc(); // no-return
    v17 = sub_8a716c(**(int8 **)(*dat_1895f80 + 0xa0),0);
    if (!**(int8 **)(*v4 + 0xa0))
      sub_11bd7bc(); // no-return
    v18 = sub_8a65f0(**(int8 **)(*v4 + 0xa0),0);
    v29 = *dat_185fd28;
    if ((*(uint1 *)(v29 + 0x10a) & 1) && (!*(int4 *)(v29 + 0xbc)))
      sub_11a71d4(v29);
    sub_673c70(v17,v18,v30);
    v19 = sub_854be4(0,0);
    if (!v19)
      sub_11bd7bc(); // no-return
    v20 = sub_854c88(v19,0);
    if (!**(int8 **)(*v4 + 0xa0))
      sub_11bd7bc(); // no-return
    v21 = sub_8a716c(**(int8 **)(*v4 + 0xa0),0);
    if (!v21)
      sub_11bd7bc(); // no-return
    if (!v20)
      sub_11bd7bc(); // no-return
    sub_611f58(v20,*(unsigned long *)(v21 + 0x10),0);
  }
  if (!a2)
    sub_11bd7bc(); // no-return
  if (sub_8a126c(a2,0) & 1) {
    v22 = sub_854be4(0,0);
    if (!v22)
      sub_11bd7bc(); // no-return
    v23 = sub_854c88(v22,0);
    if (!v23)
      sub_11bd7bc(); // no-return
    v24 = sub_6136e0(v23,0);
    if (!a2)
      sub_11bd7bc(); // no-return
    v5 = sub_89f8c4(a2,0);
    v25 = sub_8a0778(a2,0);
    if (!v25)
      sub_11bd7bc(); // no-return
    if (!v24)
      sub_11bd7bc(); // no-return
    sub_913540(v24,v5,*(unsigned long *)(v25 + 0x10),0);
  }
  v26 = (void *)sub_854be4(0,0);
  if (!v26)
    sub_11bd7bc(); // no-return
  sub_855d28(v26,0); // tail-call
}

// Function: sub_647d84 @ 0x647d84
void sub_647d84(undefined16 a0,float8 a1,float8 a2,void *a3,void *a4,unsigned long a5,uint4 a6,unsigned long a7)
{
  unsigned int v1; // s0 | s1 | s8
  unsigned long *v2; // ram 0x187b298 | x25
  int8 *v3; // ram 0x1895f80 | x26
  int8 *v4; // ram 0x1899ba0 | x22
  int8 *v5; // ram 0x18af978 | x24
  unsigned int v6; // w0 | w25
  unsigned int v7; // w0 | w25
  unsigned int v8; // w0 | w25
  unsigned int v9; // w0 | w1 | w22
  unsigned int v10; // w0 | w22
  int8 v11; // x0 | x22
  int8 v12; // x0 | x22
  int8 v13; // x0 | x22
  unsigned long v14; // x0 | x24
  int8 v15; // x0 | x23
  int8 v16; // x0
  int8 v17; // x0 | x23
  int8 v18; // x0 | x23
  int8 v19; // x0 | x23
  int8 v20; // x0 | x23 | x24
  int8 v21; // x0 | x24
  int8 v22; // x0 | x24
  int8 v23; // x0 | x24
  int8 v24; // x0 | x22
  int8 v25; // x0 | x22
  int8 v26; // x0 | x22
  int8 v27; // x0
  int8 *v28; // x0 | x21
  int8 v29; // x0
  int8 *v30; // x0 | x21
  int8 v31; // x0
  int8 v32; // x0 | x21
  int8 v33; // x0 | x22
  int8 v34; // x0 | x23
  unsigned long v35; // x0 | x23
  int8 v36; // x0 | x22
  struct_4 *v37; // x0 | x21
  unsigned long v38; // x1
  int8 v39; // x8
  unsigned long v40; // x21
  int8 *v41; // x0 | x21
  int8 v42; // x23
  unsigned long v43; // x24
  int8 v44; // x22 | x25
  unsigned long v45; // d0 | d8
  
  if (!(dat_195e449 & 1)) {
    sub_11951ec(*dat_1855c70);
    dat_195e449 = 1;
  }
  ((unsigned long *)a3)[5] = a5;
  v11 = sub_eb6c48(a3,0);
  if (!v11)
    sub_11bd7bc(); // no-return
  v12 = sub_ae3b48(v11,*dat_18b03b8);
  ((int8 *)a3)[3] = v12;
  if (!v12)
    sub_11bd7bc(); // no-return
  sub_7473d4(v12,0,0);
  v43 = ((unsigned long *)a3)[3];
  v13 = sub_11ca368(*dat_18a6d18);
  sub_74938c(v13,a4,v43,0);
  if (!v13)
    sub_11bd7bc(); // no-return
  sub_74961c(v13,a7,0);
  sub_74a03c(v13,a7,0);
  if (a6 & 1) {
    if (!v13)
      sub_11bd7bc(); // no-return
    v14 = sub_7493d8(v13,0);
    v15 = sub_11ca368(*dat_18a3f00);
    sub_7928bc(v15,v14,0);
    if (!v15)
      sub_11bd7bc(); // no-return
    sub_792978(v15,0);
  }
  v3 = dat_1895f80;
  if (**(int8 **)(*dat_1895f80 + 0xa0)) {
    v16 = *dat_185fd28;
    if ((*(uint1 *)(v16 + 0x10a) & 1) && (!*(int4 *)(v16 + 0xbc)))
      sub_11a71d4(v16);
    if (sub_67341c(0,0) & 1) {
      if (!**(int8 **)(*v3 + 0xa0))
        sub_11bd7bc(); // no-return
      v17 = sub_89c9c4(**(int8 **)(*v3 + 0xa0),0);
      if (!v17)
        sub_11bd7bc(); // no-return
      if (sub_8a13b4(v17,0) & 1) {
        a1 = 5.26354424712089e-315;
        v1 = 0x3f800000;
        if (!(a6 & 1))
          v1 = 0;
        if (!v13)
          sub_11bd7bc(); // no-return
        sub_749f88(v1,v13,0);
      }
    }
  }
  if (!v13)
    sub_11bd7bc(); // no-return
  sub_749de8(v13,0);
  v5 = dat_18af978;
  if (**(int8 **)(*v3 + 0xa0)) {
    v42 = **(int8 **)(*dat_18af978 + 0xa0);
    if (!v42)
      sub_11bd7bc(); // no-return
    if (!(sub_848e3c(v42,0) & 1)) {
      if (!**(int8 **)(*v5 + 0xa0))
        sub_11bd7bc(); // no-return
      v18 = sub_848b88(**(int8 **)(*v5 + 0xa0),0);
      if (!v18)
        sub_11bd7bc(); // no-return
      v19 = sub_89da7c(v18,0);
      v2 = dat_187b298;
      if (!v19)
        sub_11bd7bc(); // no-return
      v20 = sub_ad7bec(v19,*dat_187b298);
      if (!**(int8 **)(*v5 + 0xa0))
        sub_11bd7bc(); // no-return
      v21 = sub_848cb0(**(int8 **)(*v5 + 0xa0),0);
      if (!v21)
        sub_11bd7bc(); // no-return
      v22 = sub_89da7c(v21,0);
      if (!v22)
        sub_11bd7bc(); // no-return
      v23 = sub_ad7bec(v22,*v2);
      v44 = **(int8 **)(*v3 + 0xa0);
      if (!v44)
        sub_11bd7bc(); // no-return
      if (sub_8a6528(v44,0) & 1) { // branch-flip
        if (!v13)
          sub_11bd7bc(); // no-return
        v6 = sub_730ebc(v13,0);
        if (!v20)
          sub_11bd7bc(); // no-return
        sub_8b4168(v20,v6,0);
        if (!v13)
          sub_11bd7bc(); // no-return
        v7 = sub_730ebc(v13,0);
        if (!v23)
          sub_11bd7bc(); // no-return
        sub_8b4168(v23,v7,0);
        if (!v13)
          sub_11bd7bc(); // no-return
        v8 = sub_742570(v13,0);
        if (!v20)
          sub_11bd7bc(); // no-return
        sub_8b4158(v20,v8,0);
        if (!v13)
          sub_11bd7bc(); // no-return
        v9 = sub_742570(v13,0);
        if (!v23)
          sub_11bd7bc(); // no-return
        v20 = v23;
      }
      else {
        if (!v23)
          sub_11bd7bc(); // no-return
        if (sub_8b4160(v23,0) != 5) goto label_648290;
        if (!(a6 & 1)) {
          if (!v13)
            sub_11bd7bc(); // no-return
          v10 = sub_730ebc(v13,0);
          if (!v23)
            sub_11bd7bc(); // no-return
          sub_8b4168(v23,v10,0);
        }
        if (!**(int8 **)(*v3 + 0xa0))
          sub_11bd7bc(); // no-return
        v24 = sub_89c9c4(**(int8 **)(*v3 + 0xa0),0);
        if (!v24)
          sub_11bd7bc(); // no-return
        if (!(sub_8a0e64(v24,0) & 1)) {
          v44 = **(int8 **)(*v3 + 0xa0);
          if (!v44)
            sub_11bd7bc(); // no-return
          if (!(sub_8a6494(v44,0) & 1)) goto label_648290;
        }
        if (!**(int8 **)(*v3 + 0xa0))
          sub_11bd7bc(); // no-return
        v25 = sub_89c9c4(**(int8 **)(*v3 + 0xa0),0);
        if (!v25)
          sub_11bd7bc(); // no-return
        v26 = sub_8a07fc(v25,0);
        if (!v26)
          sub_11bd7bc(); // no-return
        v9 = *(unsigned int *)(v26 + 0xa4);
        if (!v20)
          sub_11bd7bc(); // no-return
      }
      sub_8b4158(v20,v9,0);
    }
  }
label_648290:
  if (!a4)
    sub_11bd7bc(); // no-return
  v40 = ((unsigned long *)a4)[6];
  v27 = *dat_1874568;
  if ((*(uint1 *)(v27 + 0x10a) & 1) && (!*(int4 *)(v27 + 0xbc)))
    sub_11a71d4(v27);
  v38 = *dat_1858808;
  v28 = (int8 *)sub_1123eb4(0,sub_cd2a7c(0,v38,v40,0),0);
  v4 = dat_1899ba0;
  v41 = NULL;
  if (v28) {
    if (*v28 != *dat_189c748)
      v28 = NULL;
    v41 = v28;
  }
  v29 = *dat_1899ba0;
  if ((*(uint1 *)(v29 + 0x10a) & 1) && (!*(int4 *)(v29 + 0xbc)))
    sub_11a71d4(v29);
  if (sub_111d060(0,v41,0,0) & 1) {
    v30 = (int8 *)sub_1123eb4(0,*dat_1892ed8,0);
    v41 = NULL;
    if (v30) {
      if (*v30 != *dat_189c748)
        v30 = NULL;
      v41 = v30;
    }
  }
  v31 = *v4;
  if ((*(uint1 *)(v31 + 0x10a) & 1) && (!*(int4 *)(v31 + 0xbc)))
    sub_11a71d4(v31);
  v32 = sub_ad249c(0,v41,*dat_185ef50);
  if (!v32)
    sub_11bd7bc(); // no-return
  v33 = sub_ebb7d8(v32,0);
  v34 = sub_eb6c48(a3,0);
  if (!v34)
    sub_11bd7bc(); // no-return
  v35 = sub_ebb7d8(v34,0);
  if (!v33)
    sub_11bd7bc(); // no-return
  sub_112a838(v33,v35,0);
  if (!v32)
    sub_11bd7bc(); // no-return
  v36 = sub_ebb7d8(v32,0);
  v39 = *dat_18a6ac8;
  if ((*(uint1 *)(v39 + 0x10a) & 1) && (!*(int4 *)(v39 + 0xbc)))
    sub_11a71d4(v39);
  v45 = sub_1125550(0,0);
  if (!v36)
    sub_11bd7bc(); // no-return
  sub_1129e04(v45,a1,a2,v36,0);
  if (!v32)
    sub_11bd7bc(); // no-return
  v37 = (struct_4 *)sub_ae3c80(v32,*dat_1857100);
  ((struct_4 **)a3)[4] = v37;
  if (!v37)
    sub_11bd7bc(); // no-return
  sub_8975c0(v37,a6 & 1,0); // tail-call
}

// Function: sub_649294 @ 0x649294
void sub_649294(unsigned long a0,void *a1)
{
  unsigned int v1; // w19
  int8 v2; // x0
  
  if (!(dat_195e458 & 1)) {
    sub_11951ec(*dat_187a2d0);
    dat_195e458 = 1;
  }
  if (!a1)
    sub_11bd7bc(); // no-return
  v1 = ((unsigned int *)a1)[6];
  v2 = *dat_185cbe8;
  if ((*(uint1 *)(v2 + 0x10a) & 1) && (!*(int4 *)(v2 + 0xbc)))
    sub_11a71d4(v2);
  sub_85148c(0,1,v1,0); // tail-call
}

// Function: sub_72b794 @ 0x72b794
void sub_72b794(void *a0) // return-dupe
{
  void *v1; // x0 | x19
  int8 v2; // x0 | x20
  unsigned long v3; // x1
  unsigned long v4; // x2
  
  v1 = a0;
  if (!(dat_195ec59 & 1)) {
    v1 = (void *)sub_11951ec(*dat_187f8e8);
    dat_195ec59 = 1;
  }
  if (!(dat_195ec45 & 1)) {
    v1 = (void *)sub_11951ec(*dat_18695b8);
    dat_195ec45 = 1;
  }
  v2 = sub_729080(v1,**(unsigned int **)(*dat_188caa0 + 0xa0));
  if (!v2)
    sub_11bd7bc(); // no-return
  v3 = *dat_18a03d8;
  if ((int4)sub_10af39c(v2,v3) > 0) {
    if (!v2)
      sub_11bd7bc(); // no-return
    v4 = *dat_1891340;
    ((unsigned long *)a0)[0x2c] = sub_10af3a4(v2,0,v4);
  }
}

// Function: sub_72d018 @ 0x72d018
void sub_72d018(struct_6 *a0,int4 a1)
{
  uint4 v1; // w8
  unsigned long *v2; // ram 0x18712e0 | x23
  unsigned long *v3; // ram 0x1874eb8 | x24 | x9
  unsigned long *v4; // ram 0x18a1408 | x9
  int8 v5; // x0
  unsigned long v6; // x0 | x21
  unsigned long v7; // x0 | x21
  int8 v8; // x0 | x1 | x19 | x20
  unsigned long v9; // x0 | x20
  unsigned long v10; // x0 | x20
  struct_5 *v11; // x0 | x19 | x20
  unsigned long *v12; // ram 0x18843d0 | ram 0x18882c8 | ram 0x18ad208 | x8
  int8 v13; // x8
  unsigned long v14; // x8
  unsigned long *v15; // ram 0x187b5b0 | ram 0x18ad4c0 | x8
  unsigned long v16; // x8
  unsigned long v17; // x0 | x19
  unsigned long v18; // x19 | x20
  unsigned long v19; // x0 | x21
  unsigned long v20; // x21
  unsigned long v21; // x21
  unsigned long v22; // x21 | x23
  
  if (!(dat_195ec67 & 1)) {
    sub_11951ec(*dat_1887288);
    dat_195ec67 = 1;
  }
  a0->field_0x178 = 1;
  if (!(dat_195ec45 & 1)) {
    sub_11951ec(*dat_18695b8);
    dat_195ec45 = 1;
  }
  v3 = dat_1874eb8;
  v2 = dat_18712e0;
  v1 = **(int4 **)(*dat_188caa0 + 0xa0) - 2;
  if (5 < v1) {
    v19 = 0;
    v17 = 0;
    goto label_72d1d0;
  }
  if (7 < *(uint4 *)((int4)v1 * 4L + 0x129e3c0))
    return;
  switch(**(int4 **)(*dat_188caa0 + 0xa0)) {
    case 2:
      v12 = dat_18882c8;
      break;
    case 3:
      v12 = dat_18843d0;
      break;
    case 4:
      v22 = *dat_18712e0;
      v17 = sub_11ca368(*dat_1874eb8);
      sub_8561a0(v17,a0,v22,0);
      v22 = *v2;
      goto label_72d17c;
    case 5:
      v20 = *dat_185eb28;
      v17 = sub_11ca368(*dat_1874eb8);
      sub_8561a0(v17,a0,v20,0);
      v22 = *dat_18712e0;
label_72d17c:
      v19 = sub_11ca368(*v3);
      sub_8561a0(v19,a0,v22,0);
      goto label_72d1d0;
    default:
      v12 = dat_18ad208;
    
  }
  v21 = *v12;
  v17 = sub_11ca368(*dat_1874eb8);
  sub_8561a0(v17,a0,v21,0);
  v19 = 0;
label_72d1d0:
  switch(a1) {
    case 1:
      v5 = *dat_186dec0;
      if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc)))
        sub_11a71d4(v5);
      v6 = sub_753780(0,*dat_188f638,0);
      v18 = a0->field_0x158;
      v13 = *dat_1874568;
      if ((*(uint1 *)(v13 + 0x10a) & 1) && (!*(int4 *)(v13 + 0xbc)))
        sub_11a71d4(v13);
      v7 = sub_ccefbc(0,v6,v18,0);
      v8 = sub_11ca368(*dat_1883bf0);
      sub_856014(v8,0);
      if (!v8)
        sub_11bd7bc(); // no-return
      v15 = dat_187b5b0;
      break;
    case 2:
      v5 = *dat_186dec0;
      if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc)))
        sub_11a71d4(v5);
      v7 = sub_753780(0,*dat_18814b8,0);
      v8 = sub_11ca368(*dat_1883bf0);
      sub_856014(v8,0);
      if (!v8)
        sub_11bd7bc(); // no-return
      v15 = dat_18ad4c0;
      break;
    case 3:
      v5 = *dat_186dec0;
      if ((*(uint1 *)(v5 + 0x10a) & 1) && (!*(int4 *)(v5 + 0xbc)))
        sub_11a71d4(v5);
      v9 = sub_753780(0,*dat_186c268,0);
      v18 = a0->field_0x158;
      v13 = *dat_1874568;
      if ((*(uint1 *)(v13 + 0x10a) & 1) && (!*(int4 *)(v13 + 0xbc)))
        sub_11a71d4(v13);
      v10 = sub_ccefbc(0,v9,v18,0);
      v8 = sub_11ca368(*dat_1883bf0);
      sub_856014(v8,0);
      if (!v8)
        sub_11bd7bc(); // no-return
      *(unsigned long *)(v8 + 0x18) = *dat_1858f70;
      *(unsigned long *)(v8 + 0x20) = v10;
      *(char *)(v8 + 0x9a) = 1;
      *(char *)(v8 + 0x6d) = 1;
      *(unsigned long *)(v8 + 0x40) = v19;
      goto label_72d54c;
    default:
      v8 = sub_11ca368(*dat_1883bf0);
      sub_856014(v8,0);
      v4 = dat_18a1408;
      if (!v8)
        sub_11bd7bc(); // no-return
      *(unsigned long *)(v8 + 0x18) = *dat_1866e98;
      v16 = *v4;
      *(char *)(v8 + 0x6d) = 1;
      *(unsigned long *)(v8 + 0x40) = v19;
      *(unsigned long *)(v8 + 0x20) = v16;
label_72d54c:
      *(unsigned long *)(v8 + 0x30) = *dat_187ab70;
      v11 = (struct_5 *)sub_855148(0,0);
      if (!v11)
        sub_11bd7bc(); // no-return
      sub_8561b0(v11,v8,0,0,0); // return-dupe, tail-call
      return;
    
  }
  v14 = *v15;
  *(unsigned long *)(v8 + 0x20) = v7;
  *(char *)(v8 + 0x9a) = 1;
  *(char *)(v8 + 0x6d) = 1;
  *(unsigned long *)(v8 + 0x18) = v14;
  *(unsigned long *)(v8 + 0x40) = v17;
  *(unsigned long *)(v8 + 0x30) = *dat_187ab70;
  v11 = (struct_5 *)sub_855148(0,0);
  if (!v11)
    sub_11bd7bc(); // no-return
  sub_8561b0(v11,v8,0,0,0);
  return;
}

// Function: sub_63b998 @ 0x63b998
void sub_63b998(void *a0,unsigned long a1,int8 a2,unsigned long a3)
{
  uint1 v1; // w10
  unsigned long *v2; // ram 0x1863e80 | x23
  unsigned long *v3; // ram 0x1870698 | x21
  unsigned long *v4; // ram 0x18a2d20 | x22
  unsigned long v5; // stack - 0x78
  int4 v6; // stack - 0x9c | w0 | w8
  unsigned int v7; // stack - 0x84 | w0
  unsigned int v8; // w0 | w28
  unsigned int v9; // w0 | w19
  unsigned int v10; // w0 | w20
  unsigned int v11; // w0 | w23
  unsigned int v12; // w0 | w21
  unsigned int v13; // w0 | w22
  unsigned int v14; // w0 | w25
  uint4 v15; // w0
  int8 v16; // x0 | x20
  int8 *v17; // x0 | x19
  int8 v18; // stack - 0x90 | x0 | x20
  int8 v19; // stack - 0x98 | x0 | x23
  unsigned long v20; // x0 | x19
  int8 v21; // x0 | x26
  unsigned long v22; // stack - 0x80 | x0
  int8 v23; // x0 | x26
  unsigned long v24; // x0 | x19
  int8 v25; // x0 | x20
  int8 v26; // x0 | x19
  unsigned long v27; // x1
  int8 *v28; // x0 | x19
  int4 v29; // w24
  unsigned long v30; // stack - 0x70
  unsigned long v31; // stack - 0x68
  
  if (!(dat_195e3db & 1)) {
    sub_11951ec(*dat_186b908);
    dat_195e3db = 1;
  }
  v30 = 0;
  v31 = 0;
  v5 = 0;
  if (!((int8 *)a0)[3])
    sub_11bd7bc(); // no-return
  sub_10adc24(((int8 *)a0)[3],*dat_188d1a0);
  if (!a2)
    sub_11bd7bc(); // no-return
  v16 = sub_eb2514(a2,0);
  if (!v16)
    sub_11bd7bc(); // no-return
  if (!*(int4 *)(v16 + 0x18))
    sub_11bd6a0((void *)sub_11be3a8(),0); // no-return
  if (!a2)
    sub_11bd7bc(); // no-return
  v17 = (int8 *)sub_eb20e4(a2,*(unsigned long *)(v16 + 0x20),0);
  v28 = NULL;
  if (v17) {
    v1 = *(uint1 *)(*dat_1890a00 + 0x104);
    if (v1 <= *(uint1 *)(*v17 + 0x104)) { // branch-flip
      if (*(int8 *)(*(int8 *)(*v17 + 0xb0) + v1 * 8UL + -8) != *dat_1890a00)
        v17 = NULL;
      v28 = v17;
    }
    else {
      v28 = NULL;
    }
  }
  v18 = sub_11ca368(*dat_1855800);
  sub_10ac4cc(v18,*dat_185ac58);
  v19 = sub_11ca368(*dat_1866c28);
  sub_a4e5dc(v19,0);
  if (!v28)
    sub_11bd7bc(); // no-return
  v20 = sub_112873c(v28,0);
  if (!v19)
    sub_11bd7bc(); // no-return
  sub_a4e64c(v19,v20,0);
  v6 = sub_a4e780(v19,0);
  v29 = 0;
  while (v6 > v29) {
    if (!v19)
      sub_11bd7bc(); // no-return
    v21 = sub_a4e758(v19,v29,0);
    if (!v21)
      sub_11bd7bc(); // no-return
    v22 = sub_a4e428(v21,*dat_188e418,0);
    v7 = sub_a4ec20(v21,*dat_186ff50,0);
    v8 = sub_a4ec20(v21,*dat_1865780,0);
    v9 = sub_a4ec20(v21,*dat_1897050,0);
    v10 = sub_a4ec20(v21,*dat_1877870,0);
    v11 = sub_a4ec20(v21,*dat_18816d0,0);
    v12 = sub_a4ec20(v21,*dat_1899150,0);
    v13 = sub_a4ec20(v21,*dat_1889758,0);
    v14 = sub_a4ec20(v21,*dat_18a4138,0);
    v15 = sub_a4e450(v21,*dat_18b0240,0);
    v23 = sub_11ca368(*dat_188d548);
    sub_5b63d8(v23,0);
    if (!v23)
      sub_11bd7bc(); // no-return
    sub_5b63e8(v23,v22,0);
    sub_5b6408(v23,v7,0);
    sub_5b6418(v23,v8,0);
    sub_5b6428(v23,v9,0);
    sub_5b6438(v23,v10,0);
    sub_5b6448(v23,v11,0);
    sub_5b63f8(v23,v12,0);
    sub_5b6468(v23,v13,0);
    sub_5b6458(v23,v14,0);
    sub_5b6550(v23,v15 & 1,0);
    if (!v18)
      sub_11bd7bc(); // no-return
    sub_10ad4d8(v18,v23,*dat_1863e80);
    v29 += 1;
  }
  if (!v18)
    sub_11bd7bc(); // no-return
  sub_10ae6cc(&v5,v18,*dat_18881d8);
  v4 = dat_18a2d20;
  v3 = dat_1870698;
  v2 = dat_1863e80;
  while (v27 = *v3, sub_bbe650(&v5,v27) & 1) {
    v24 = sub_bbe71c(&v5,*v4);
    if (!((int8 *)a0)[3])
      sub_11bd7bc(); // no-return
    sub_10ad4d8(((int8 *)a0)[3],v24,*v2);
  }
  sub_bbe638(&v5,*dat_18834d8);
  v25 = sub_120b36c(0,0);
  if (!v25)
    sub_11bd7bc(); // no-return
  sub_120c3c8(v25,((unsigned long *)a0)[3],0);
  v26 = sub_7a3e9c(0,0);
  if (!v26)
    sub_11bd7bc(); // no-return
  sub_7a4190(v26,*dat_187c030,a3,0);
}

// Function: sub_11e93e0 @ 0x11e93e0
bool sub_11e93e0(void *a0)
{
  return ((((((int4 *)a0)[0x19]) || (((int4 *)a0)[0x17])) || (((int4 *)a0)[0x18])) || (((int4 *)a0)[0x1a] != 0));
}

