// Function: sub_68d774 @ 0x68d774
unsigned long sub_68d774(void *a0,unsigned long a1)
{
  unsigned long v1; // x0
  
  if (!(dat_195e694 & 1)) {
    sub_11951ec(*dat_186e978);
    dat_195e694 = 1;
  }
  if (!((void **)a0)[5])
    sub_11bd7bc(); // no-return
  v1 = sub_10adf74(((void **)a0)[5],a1,(void *)*dat_18906a0); // tail-call
  return v1;
}

// Function: sub_684524 @ 0x684524
unsigned long sub_684524(void *a0)
{
  unsigned long v1; // x0 | x20
  unsigned long v2; // x19
  
  if (!(dat_195e695 & 1)) {
    sub_11951ec(*dat_1856ab0);
    dat_195e695 = 1;
  }
  v2 = ((unsigned long *)a0)[5];
  v1 = sub_11ca368(*dat_188c040);
  sub_10ac57c(v1,v2,*dat_18a74d8);
  return v1;
}

// Function: sub_672d9c @ 0x672d9c
unsigned long sub_672d9c(void *a0,unsigned long a1)
{
  int8 v1; // x0 | x21
  unsigned long v2; // x0 | x20
  unsigned long v3; // x0
  struct_0 *v4; // x19
  unsigned long v5; // x22
  
  if (!(dat_195e69c & 1)) {
    sub_11951ec(*dat_1885700);
    dat_195e69c = 1;
  }
  v1 = sub_11ca368(*dat_185da88);
  sub_ce1f90(v1,0);
  if (!v1)
    sub_11bd7bc(); // no-return
  *(unsigned long *)(v1 + 0x10) = a1;
  v4 = ((struct_0 **)a0)[5];
  v5 = *dat_188de18;
  v2 = sub_11ca368(*dat_186fd68);
  sub_e704e4(v2,v1,v5,*dat_18b2760);
  if (!v4)
    sub_11bd7bc(); // no-return
  v3 = sub_10adde0(v4,v2,(void *)*dat_1857398); // tail-call
  return v3;
}

// Function: sub_6e85b8 @ 0x6e85b8
void sub_6e85b8(void *a0,int4 a1)
{
  int8 *v1; // ram 0x188d518 | x24
  int8 *v2; // ram 0x18a6168 | x27
  unsigned long v3; // stack - 0x70 | x1
  unsigned int v4; // w0 | w23
  uint4 v5; // w0
  int4 v6; // w0 | w23
  unsigned int v7; // w0 | w21
  unsigned int v8; // w0 | w23
  int8 v9; // x0 | x19
  int8 v10; // x0 | x23
  int8 v11; // x0 | x23
  int8 v12; // x0 | x21
  struct_1 *v13; // x0 | x19
  int8 v14; // x0 | x20
  int8 v15; // x0 | x22
  int8 v16; // x0 | x22
  int8 v17; // x0 | x8
  int8 v18; // x0 | x23
  int8 v19; // x0 | x23
  unsigned long v20; // x0 | x21
  unsigned long v21; // x0 | x24
  int8 v22; // x0 | x20
  int8 v23; // x0 | x22
  int8 v24; // x0
  int8 v25; // x0 | x20
  int8 v26; // x0 | x20
  int8 v27; // x0 | x21
  int8 v28; // x0 | x20
  int8 v29; // x0 | x20
  int8 v30; // x0 | x19
  unsigned long v31; // x0 | x21
  unsigned long v32; // x2
  unsigned long v33; // x3
  int8 v34; // x22
  int8 *v35; // x22
  unsigned long v36; // x23
  int8 v37; // x24 | x25
  unsigned long v38; // x25
  unsigned long v39; // x25
  unsigned long v40; // stack - 0x68 | x2
  
  if (!(dat_195ea07 & 1)) {
    sub_11951ec(*dat_1878d50);
    dat_195ea07 = 1;
  }
  v9 = sub_11ca368(*dat_1892cc8);
  sub_ce1f90(v9,0);
  if (!v9)
    sub_11bd7bc(); // no-return
  *(void **)(v9 + 0x18) = a0;
  v34 = ((int8 *)a0)[0x1e];
  v10 = sub_6e26cc(a0);
  if (!v10)
    sub_11bd7bc(); // no-return
  v4 = sub_5e1120(v10,0);
  if (!v34)
    sub_11bd7bc(); // no-return
  v11 = sub_10af3a4(v34,v4,*dat_188d5f8);
  if (!v9)
    sub_11bd7bc(); // no-return
  *(int8 *)(v9 + 0x10) = v11;
  v1 = dat_188d518;
  if (!v9)
    sub_11bd7bc(); // no-return
  if (!v11)
    sub_11bd7bc(); // no-return
  if (!**(int8 **)(*dat_188d518 + 0xa0))
    sub_11bd7bc(); // no-return
  v5 = sub_120e274(**(int8 **)(*dat_188d518 + 0xa0),*(unsigned long *)(v11 + 0x18),0);
  if ((a1 != 6) && (!((v5 ^ 1) & 1))) {
    if (!v9)
      sub_11bd7bc(); // no-return
    if (!*(int8 *)(v9 + 0x10))
      sub_11bd7bc(); // no-return
    if (!**(int8 **)(*v1 + 0xa0))
      sub_11bd7bc(); // no-return
    v12 = sub_120e890(**(int8 **)(*v1 + 0xa0),*(unsigned long *)(*(int8 *)(v9 + 0x10) + 0x18),0);
    if (!v12)
      return;
    v13 = (struct_1 *)sub_855148(0,0);
    v14 = sub_6e8d78(a0,v12,1);
  }
  else {
    v15 = sub_854be4(0,0);
    if (!v15)
      sub_11bd7bc(); // no-return
    v16 = sub_854c88((void *)v15,0);
    if (!v16)
      sub_11bd7bc(); // no-return
    if (!(sub_6130d8(v16,0) & 1))
      sub_6e8e14(a0,0x2e);
    v2 = dat_18a6168;
    v17 = *dat_18a6168;
    if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
      sub_11a71d4(v17);
      v17 = *v2;
    }
    *(int4 *)(*(int8 *)(v17 + 0xa0) + 0x18) = a1;
    if (!**(int8 **)(*v2 + 0xa0))
      sub_11bd7bc(); // no-return
    if (*(int4 *)(**(int8 **)(*v2 + 0xa0) + 0x10) != 1) // branch-flip
      v35 = NULL;
    else {
      v17 = *v2;
      if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
        sub_11a71d4(v17);
        v17 = *v2;
      }
      if (!**(int8 **)(v17 + 0xa0))
        sub_11bd7bc(); // no-return
      v35 = *(int8 **)(**(int8 **)(v17 + 0xa0) + 0x38);
    }
    v18 = sub_854be4(0,0);
    if (!v18)
      sub_11bd7bc(); // no-return
    v19 = sub_854c88((void *)v18,0);
    if (!v9)
      sub_11bd7bc(); // no-return
    v37 = *(int8 *)(v9 + 0x10);
    if (!v37)
      sub_11bd7bc(); // no-return
    v17 = *v2;
    v38 = *(unsigned long *)(v37 + 0x18);
    if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
      sub_11a71d4(v17);
      v17 = *v2;
    }
    if (!v19)
      sub_11bd7bc(); // no-return
    v6 = sub_6185a0(v19,v37,v38,v35,*(unsigned int *)(*(int8 *)(v17 + 0xa0) + 0x18),0);
    if (v6 != 1) {
      if (a1 == 5) {
        if (!**(int8 **)(*dat_1854f18 + 0xa0))
          sub_11bd7bc(); // no-return
        v20 = sub_68e27c(**(int8 **)(*dat_1854f18 + 0xa0),0);
        v17 = *v2;
        if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
          sub_11a71d4(v17);
          v17 = *v2;
        }
        if (!*(int8 *)(*(int8 *)(v17 + 0xa0) + 0x68)) {
          v39 = *dat_186f908;
          v21 = sub_11ca368(*dat_1861640);
          sub_f1cc2c(v21,0,v39,*dat_18ad7b8);
          v17 = *v2;
          if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
            sub_11a71d4(v17);
            v17 = *v2;
          }
          *(unsigned long *)(*(int8 *)(v17 + 0xa0) + 0x68) = v21;
          v17 = *v2;
        }
        if ((*(uint1 *)(v17 + 0x10a) & 1) && (!*(int4 *)(v17 + 0xbc))) {
          sub_11a71d4(v17);
          v17 = *v2;
        }
        v32 = *(unsigned long *)(*(int8 *)(v17 + 0xa0) + 0x68);
        v33 = *dat_18650a8;
        if (2 <= (int4)sub_d8ed40(0,v20,v32,v33)) {
          v24 = *dat_18b2650;
          if ((*(uint1 *)(v24 + 0x10a) & 1) && (!*(int4 *)(v24 + 0xbc)))
            sub_11a71d4(v24);
          v25 = sub_7e9e94(0,0);
          if (!v25)
            sub_11bd7bc(); // no-return
          v26 = sub_7e9dfc(v25,0);
          if (!v9)
            sub_11bd7bc(); // no-return
          if (!*(int8 *)(v9 + 0x10))
            sub_11bd7bc(); // no-return
          if (!v26)
            sub_11bd7bc(); // no-return
          v27 = sub_5e89ec(v26,*(unsigned long *)(*(int8 *)(v9 + 0x10) + 0x18),0);
          v28 = sub_921c0c(0,0);
          if (!v9)
            sub_11bd7bc(); // no-return
          if (!*(int8 *)(v9 + 0x10))
            sub_11bd7bc(); // no-return
          v3 = 0;
          v40 = 0;
          sub_5f23c4(&v3,*dat_1863b48,*(unsigned long *)(*(int8 *)(v9 + 0x10) + 0x18),0);
          if (v27) {
            if (v28) {
              sub_93d570();
              return;
            }
            sub_11bd7bc(); // no-return
          }
          sub_11bd7bc(); // no-return
        }
      }
      if (v35) // branch-flip
        v7 = (**(code **)(*v35 + 0x150))(v35,*(unsigned long *)(*v35 + 0x158));
      else {
        if (!v9)
          sub_11bd7bc(); // no-return
        if (!*(int8 *)(v9 + 0x10))
          sub_11bd7bc(); // no-return
        v7 = sub_73fa88(*(int8 *)(v9 + 0x10),0);
      }
      if (v6 == 3) {
        v29 = sub_921c0c(0,0);
        if (!v9)
          sub_11bd7bc(); // no-return
        if (!*(int8 *)(v9 + 0x10))
          sub_11bd7bc(); // no-return
        v3 = 0;
        v40 = 0;
        sub_5f23c4(&v3,*dat_1863b48,*(unsigned long *)(*(int8 *)(v9 + 0x10) + 0x18),0);
        v30 = sub_11ca368(*dat_18583c0);
        sub_5f2290(v30,0);
        if (!v30)
          sub_11bd7bc(); // no-return
        *(unsigned int *)(v30 + 0x10) = v7;
        if (v29) {
          sub_921c5c();
          return;
        }
        sub_11bd7bc(); // no-return
      }
      if (v6 != 2) {
        if (v9) {
          sub_6e907c(a0,*(int8 *)(v9 + 0x10)); // tail-call
          return;
        }
        sub_11bd7bc(); // no-return
      }
      v22 = sub_921c0c(0,0);
      if (!v9)
        sub_11bd7bc(); // no-return
      if (!*(int8 *)(v9 + 0x10))
        sub_11bd7bc(); // no-return
      v3 = 0;
      v40 = 0;
      sub_5f23c4(&v3,*dat_1863b48,*(unsigned long *)(*(int8 *)(v9 + 0x10) + 0x18),0);
      v23 = sub_11ca368(*dat_18583c0);
      sub_5f2290(v23,0);
      if (*(int8 *)(v9 + 0x10)) {
        v8 = sub_73f9e8(*(int8 *)(v9 + 0x10),0);
        if (!v23)
          sub_11bd7bc(); // no-return
        *(unsigned int *)(v23 + 0x14) = v8;
        *(unsigned int *)(v23 + 0x10) = v7;
        v36 = *dat_185c8a8;
        v31 = sub_11ca368(*dat_1874eb8);
        sub_8561a0(v31,v9,v36,0);
        if (v22) {
          sub_93d640(v22,v3,v40,v23,*dat_1875428,v31,0,0,0,0);
          return;
        }
        sub_11bd7bc(); // no-return
      }
      sub_11bd7bc(); // no-return
    }
    v13 = (struct_1 *)sub_855148(0,0);
    v14 = sub_6e8fa4();
  }
  if (!v13)
    sub_11bd7bc(); // no-return
  sub_8561b0(v13,v14,0,0,0); // tail-call
}

// Function: sub_6e961c @ 0x6e961c
void sub_6e961c(struct_2 *a0)
{
  unsigned long *v1; // ram 0x1879f00 | x26
  int8 *v2; // ram 0x18a6168 | x27
  int8 *v3; // ram 0x18ac1f0 | x19
  int4 v4; // stack - 0x74 | w8
  int4 v5; // stack - 0x78 | w8
  unsigned int v6; // w0 | w21
  int4 v7; // w0 | w22
  int4 v8; // w0 | w23
  int4 v9; // w0
  int4 v10; // w0 | w25
  unsigned int v11; // w0
  unsigned int v12; // w0 | w23
  int8 v13; // x0
  int8 v14; // x0 | x21
  int8 v15; // x0 | x21
  int8 v16; // x0 | x19
  int8 v17; // x0 | x19
  int8 v18; // x0
  int8 v19; // x0 | x24
  int8 v20; // x0 | x24
  int8 v21; // x0 | x24
  int8 v22; // x0 | x24
  int8 v23; // x0
  int8 v24; // x0 | x24
  int8 v25; // x0 | x24
  int8 v26; // x0 | x25
  int8 v27; // x0 | x25
  int8 v28; // x0 | x24
  unsigned long v29; // x0 | x25
  unsigned long v30; // x0 | x25
  int8 v31; // x0 | x24
  int8 v32; // x0 | x24
  unsigned long v33; // x0 | x22
  int8 v34; // x0 | x22
  int8 v35; // x0 | x21
  int8 v36; // x0 | x21
  struct_1 *v37; // x0 | x21 | x22
  int8 v38; // x0 | x20
  int8 v39; // x0 | x23
  int8 v40; // x0 | x22
  int8 v41; // x0 | x22
  int8 v42; // x0 | x22
  int8 v43; // x0 | x20
  int8 v44; // x0 | x20
  int8 *v45; // x0 | x20
  int8 v46; // x0
  int8 v47; // x0 | x19
  int8 v48; // x0 | x19
  int8 v49; // x0 | x8
  int8 v50; // x8
  int8 v51; // x8
  int8 v52; // x19
  int8 *v53; // x20
  int8 *v54; // ram 0x18730e0 | x21
  unsigned long v55; // x24
  unsigned long v56; // x24
  unsigned long v57; // x22 | x24 | x25
  unsigned long v58; // d0 | d8
  
  if (!(dat_195ea0b & 1)) {
    sub_11951ec(*dat_1879060);
    dat_195ea0b = 1;
  }
  v3 = dat_18ac1f0;
  v13 = *dat_18ac1f0;
  v5 = 0;
  v4 = 0;
  if ((*(uint1 *)(v13 + 0x10a) & 1) && (!*(int4 *)(v13 + 0xbc))) {
    sub_11a71d4(v13);
    v13 = *v3;
  }
  if (!**(int8 **)(v13 + 0xa0))
    sub_11bd7bc(); // no-return
  sub_922328(**(int8 **)(v13 + 0xa0),5,0);
  v52 = a0->field_0xf0;
  v14 = sub_6e26cc(a0);
  if (!v14)
    sub_11bd7bc(); // no-return
  v6 = sub_5e1120(v14,0);
  if (!v52)
    sub_11bd7bc(); // no-return
  v15 = sub_10af3a4(v52,v6,*dat_188d5f8);
  v16 = sub_854be4(0,0);
  if (!v16)
    sub_11bd7bc(); // no-return
  v17 = sub_854c88((void *)v16,0);
  if (!v17)
    sub_11bd7bc(); // no-return
  v7 = sub_614f18(v17,0);
  v8 = sub_614de4(v17,0);
  v2 = dat_18a6168;
  v49 = *dat_18a6168;
  if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
    sub_11a71d4(v49);
    v49 = *v2;
  }
  if (!**(int8 **)(v49 + 0xa0))
    sub_11bd7bc(); // no-return
  if (*(int4 *)(**(int8 **)(v49 + 0xa0) + 0x10) != 1) // branch-flip
    v55 = 0;
  else {
    v49 = *v2;
    if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
      sub_11a71d4(v49);
      v49 = *v2;
    }
    if (!**(int8 **)(v49 + 0xa0))
      sub_11bd7bc(); // no-return
    v55 = *(unsigned long *)(**(int8 **)(v49 + 0xa0) + 0x38);
  }
  if (!v15)
    sub_11bd7bc(); // no-return
  v49 = *v2;
  v57 = *(unsigned long *)(v15 + 0x18);
  if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
    sub_11a71d4(v49);
    v49 = *v2;
  }
  if (!v17)
    sub_11bd7bc(); // no-return
  sub_61879c(v17,v15,v57,v55,*(unsigned int *)(*(int8 *)(v49 + 0xa0) + 0x18),0);
  v18 = *dat_18b2650;
  if ((*(uint1 *)(v18 + 0x10a) & 1) && (!*(int4 *)(v18 + 0xbc)))
    sub_11a71d4(v18);
  v19 = sub_7e9e94(0,0);
  if (!v19)
    sub_11bd7bc(); // no-return
  v20 = sub_7e9db4(v19,0);
  if (!v15)
    sub_11bd7bc(); // no-return
  if (!v20)
    sub_11bd7bc(); // no-return
  v9 = sub_5badf0(v20,*(unsigned int *)(v15 + 0x70),0);
  v21 = sub_8479ec(0,0);
  if (!v21)
    sub_11bd7bc(); // no-return
  v22 = sub_847c00(v21,0);
  if (!v22)
    sub_11bd7bc(); // no-return
  sub_91c68c(v22,1,0);
  if (!v15)
    sub_11bd7bc(); // no-return
  v56 = *(unsigned long *)(v15 + 0x28);
  v23 = *dat_18730e0;
  if ((*(uint1 *)(v23 + 0x10a) & 1) && (!*(int4 *)(v23 + 0xbc)))
    sub_11a71d4(v23);
  sub_11ebfa4(0,v56,0);
  v24 = sub_7e9e94(0,0);
  if (!v24)
    sub_11bd7bc(); // no-return
  v25 = sub_7e9ddc(v24,0);
  v26 = sub_7e9e94(0,0);
  if (!v26)
    sub_11bd7bc(); // no-return
  v27 = sub_7e9ddc(v26,0);
  if (!v27)
    sub_11bd7bc(); // no-return
  sub_91c010(v27,0);
  if (!v25)
    sub_11bd7bc(); // no-return
  sub_91bbd8();
  v28 = sub_11ca368(*dat_1883408);
  sub_1007b74(v28,*dat_189c9e8);
  if (!v17)
    sub_11bd7bc(); // no-return
  v4 = sub_614f18(v17,0) - v7;
  v29 = sub_d31d78(&v4,0);
  v1 = dat_1879f00;
  if (!v28)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v28,0x28,v29,*dat_1879f00);
  if (!v17)
    sub_11bd7bc(); // no-return
  v5 = sub_614de4(v17,0) - v8;
  v30 = sub_d31d78(&v5,0);
  if (!v28)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v28,0x29,v30,*v1);
  sub_1009e0c(v28,0x17,*dat_1863b48,*v1);
  if (!v15)
    sub_11bd7bc(); // no-return
  if (!v28)
    sub_11bd7bc(); // no-return
  sub_1009e0c(v28,0x16,*(unsigned long *)(v15 + 0x18),*v1);
  sub_9222b4(0,5,v28,0);
  v31 = sub_854be4(0,0);
  if (!v31)
    sub_11bd7bc(); // no-return
  v32 = sub_854c88((void *)v31,0);
  if (!v32)
    sub_11bd7bc(); // no-return
  if (!(sub_6130d8(v32,0) & 1))
    sub_6e8e14(a0,0x2f);
  if (!v15)
    sub_11bd7bc(); // no-return
  v57 = *(unsigned long *)(v15 + 0x18);
  if (!v17)
    sub_11bd7bc(); // no-return
  v10 = sub_614f18(v17,0);
  sub_6188b0(v17,v57,v7 - v10,v8 - sub_614de4(v17,0),0);
  v49 = *v2;
  if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
    sub_11a71d4(v49);
    v49 = *v2;
  }
  if (!**(int8 **)(v49 + 0xa0))
    sub_11bd7bc(); // no-return
  if (*(int4 *)(**(int8 **)(v49 + 0xa0) + 0x10) == 2) {
    sub_6e2f00(a0,v15);
    sub_6ea0c0(a0);
    sub_6ea11c(a0);
    if (!v17)
      sub_11bd7bc(); // no-return
    sub_60fa0c(v17,0);
    sub_6ea178(a0);
    return;
  }
  if (!v15)
    sub_11bd7bc(); // no-return
  a0->field_0x108 = *(unsigned long *)(v15 + 0x18);
  v33 = sub_73f850(v15,0);
  v50 = *dat_186dec0;
  if ((*(uint1 *)(v50 + 0x10a) & 1) && (!*(int4 *)(v50 + 0xbc)))
    sub_11a71d4(v50);
  a0->field_0x118 = sub_753780(0,v33,0);
  v49 = *v2;
  if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
    sub_11a71d4(v49);
    v49 = *v2;
  }
  if (*(int4 *)(*(int8 *)(v49 + 0xa0) + 0x18) != 1) { // branch-flip
    if (!v15)
      sub_11bd7bc(); // no-return
    v57 = *(unsigned long *)(v15 + 0x18);
    v39 = sub_6e2754(a0);
    if (!v39)
      sub_11bd7bc(); // no-return
    v12 = sub_5e1120(v39,0);
    if (!v17)
      sub_11bd7bc(); // no-return
    sub_618ba0(v17,v57,v12,0,0);
    v40 = sub_80e338(0,0);
    if (!v40)
      sub_11bd7bc(); // no-return
    sub_82866c(v40,0,0);
    sub_6e5694(a0);
    v41 = sub_854be4(0,0);
    if (!v41)
      sub_11bd7bc(); // no-return
    sub_855d28(v41,0);
    sub_6e5694(a0);
    sub_7d072c(0,0,0);
    v42 = sub_5b53a8(0,0);
    if (!v42)
      sub_11bd7bc(); // no-return
    if (sub_708ec0(v42,0x48,0) & 1) {
      v43 = sub_8479ec(0,0);
      if (!v43)
        sub_11bd7bc(); // no-return
      v44 = sub_847c00(v43,0);
      v54 = dat_18730e0;
      if (!v44)
        sub_11bd7bc(); // no-return
      sub_91c68c(v44,0,0);
      v45 = (int8 *)sub_5b53a8(0,0);
      if (!v45)
        sub_11bd7bc(); // no-return
      (**(code **)(*v45 + 0x210))(v45,*(unsigned long *)(*v45 + 0x218));
      goto label_6e9f5c;
    }
    v37 = (struct_1 *)sub_855148(0,0);
    if (!v15)
      sub_11bd7bc(); // no-return
    v38 = sub_6ea464(a0,sub_73f8d8(v15,0));
    if (!v37)
      sub_11bd7bc(); // no-return
  }
  else {
    v34 = sub_11ca368(*dat_186c9b8);
    sub_120ce7c(v34,0);
    if (!v15)
      sub_11bd7bc(); // no-return
    if (!v34)
      sub_11bd7bc(); // no-return
    *(unsigned long *)(v34 + 0x30) = *(unsigned long *)(v15 + 0x18);
    v35 = sub_6e2754(a0);
    if (!v35)
      sub_11bd7bc(); // no-return
    v11 = sub_5e1120(v35,0);
    *(unsigned int *)(v34 + 0x28) = 1;
    *(unsigned int *)(v34 + 0x38) = v11;
    *(float4 *)(v34 + 0x14) = (float4)(v9 * 0x3c);
    if (!**(int8 **)(*dat_188d518 + 0xa0))
      sub_11bd7bc(); // no-return
    sub_120dc80(**(int8 **)(*dat_188d518 + 0xa0),v34,0);
    v36 = sub_854be4(0,0);
    if (!v36)
      sub_11bd7bc(); // no-return
    sub_855d28(v36,0);
    sub_6e5694(a0);
    v37 = (struct_1 *)sub_855148(0,0);
    v38 = sub_6ea3c0(a0,v34);
    if (!v37)
      sub_11bd7bc(); // no-return
  }
  sub_8561b0(v37,v38,0,0,0);
  v54 = dat_18730e0;
label_6e9f5c:
  v49 = *v2;
  if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
    sub_11a71d4(v49);
    v49 = *v2;
  }
  if (!**(int8 **)(v49 + 0xa0))
    sub_11bd7bc(); // no-return
  if (*(int4 *)(**(int8 **)(v49 + 0xa0) + 0x10) == 1) {
    v49 = *v2;
    if ((*(uint1 *)(v49 + 0x10a) & 1) && (!*(int4 *)(v49 + 0xbc))) {
      sub_11a71d4(v49);
      v49 = *v2;
    }
    if (!**(int8 **)(v49 + 0xa0))
      sub_11bd7bc(); // no-return
    v53 = *(int8 **)(**(int8 **)(v49 + 0xa0) + 0x38);
    if (!v53)
      sub_11bd7bc(); // no-return
    (**(code **)(*v53 + 400))(v53,*(unsigned long *)(*v53 + 0x198));
    sub_92bc34(0,0x9b,0);
  }
  v46 = *v54;
  if ((*(uint1 *)(v46 + 0x10a) & 1) && (!*(int4 *)(v46 + 0xbc)))
    sub_11a71d4(v46);
  sub_11eba28(0,0);
  if (!v17)
    sub_11bd7bc(); // no-return
  sub_60fa0c(v17,0);
  v47 = sub_8479ec(0,0);
  if (!v47)
    sub_11bd7bc(); // no-return
  v48 = sub_847d14(v47,0);
  v51 = *dat_185d420;
  if ((*(uint1 *)(v51 + 0x10a) & 1) && (!*(int4 *)(v51 + 0xbc)))
    sub_11a71d4(v51);
  v58 = sub_88a4b0(0,0);
  if (!v48)
    sub_11bd7bc(); // no-return
  sub_88ab1c(v58,v48,1,0);
}

// Function: sub_60f340 @ 0x60f340
unsigned long sub_60f340(void *a0)
{
  return ((unsigned long *)a0)[3];
}

// Function: sub_854be4 @ 0x854be4
unsigned long sub_854be4(void)
{
  if (!(dat_195f656 & 1)) {
    sub_11951ec(*dat_18676e0);
    dat_195f656 = 1;
  }
  return **(unsigned long **)(*dat_1856d20 + 0xa0);
}

// Function: sub_854c88 @ 0x854c88
unsigned long sub_854c88(void *a0)
{
  return ((unsigned long *)a0)[3];
}

// Function: sub_85f9d4 @ 0x85f9d4
void sub_85f9d4(void)
{
  unsigned long *v1; // ram 0x1857ef8 | x24
  unsigned long *v2; // ram 0x189e238 | x28
  unsigned long *v3; // ram 0x18ae1e8 | x25 | x27 | x28
  unsigned long *v4; // ram 0x18affc8 | x27
  int8 v5; // x0 | x23
  int8 v6; // x0 | x23
  int8 v7; // x0 | x23
  int8 v8; // x0 | x23
  int8 v9; // x0 | x23
  int8 v10; // x0 | x23
  int8 v11; // x0 | x23
  int8 v12; // x0 | x23
  int8 v13; // x0 | x23
  int8 v14; // x0 | x23
  int8 v15; // x0 | x22
  int8 v16; // x0 | x22
  int8 v17; // x0 | x22
  int8 v18; // x0 | x22
  int8 v19; // x0 | x22
  int8 v20; // x0 | x22
  int8 v21; // x0 | x22
  int8 v22; // x0 | x22
  int8 v23; // x0 | x22
  int8 v24; // x0 | x22
  int8 v25; // x0 | x22
  int8 v26; // x0 | x22
  int8 v27; // x0 | x22
  int8 v28; // x0 | x22
  int8 v29; // x0 | x22
  unsigned long v30; // x0 | x25
  unsigned long v31; // x0 | x22
  unsigned long v32; // x0 | x22
  unsigned long v33; // x0 | x25
  unsigned long v34; // x0 | x25
  unsigned long v35; // x0 | x22
  int8 *v36; // x0 | x24
  unsigned long v37; // x0 | x23
  unsigned long v38; // x0 | x25
  unsigned long v39; // x0 | x25
  unsigned long v40; // x0 | x25
  unsigned long v41; // x0 | x23
  unsigned long v42; // x0 | x22
  unsigned long v43; // x0 | x23
  unsigned long v44; // x0 | x25
  unsigned long v45; // x0 | x24
  unsigned long v46; // x0 | x23
  unsigned long v47; // x0 | x23
  unsigned long v48; // x0 | x25
  unsigned long v49; // x0 | x24
  unsigned long v50; // x0 | x23
  unsigned long v51; // x0 | x25
  int8 v52; // x8
  int8 *v53; // x19
  int8 v54; // x20
  int8 v55; // x21
  int8 v56; // x21 | x22
  unsigned long v57; // x21
  unsigned long v58; // x21
  unsigned long v59; // x21
  unsigned long v60; // x21
  unsigned long v61; // x21
  unsigned long v62; // x21
  unsigned long v63; // x22
  unsigned long v64; // x22
  unsigned long v65; // x22
  unsigned long v66; // x23
  unsigned long v67; // x23
  unsigned long v68; // x23
  unsigned long v69; // x23
  unsigned long v70; // x23
  unsigned long v71; // x23
  unsigned long v72; // x23
  unsigned long v73; // x24
  int8 v74; // x24
  unsigned long v75; // x24
  unsigned long v76; // x24
  unsigned long v77; // x24
  unsigned long v78; // x24
  unsigned long v79; // x24
  unsigned long v80; // x24
  unsigned long v81; // x24
  unsigned long v82; // x24
  int8 *v83; // x26
  
  if (!v55)
    sub_11bd7bc(); // no-return
  sub_a5a240();
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_188fef0,*(char *)(v54 + 0x358) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_188d888,*(char *)(v54 + 0x359) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a088(*(unsigned int *)(v54 + 0x344),*v53,*dat_187e578,0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18791f0,*(char *)(v54 + 0x35a) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a840(*v53,*dat_18ad7d0,*(unsigned long *)(v54 + 0x370),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1858f60,*(unsigned int *)(v54 + 0x378),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a088(*(unsigned int *)(v54 + 0x37c),*v53,*dat_18a2fb0,0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1855968,*(unsigned int *)(v54 + 0x380),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1871590,*(unsigned int *)(v54 + 900),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_185a6b0,*(unsigned int *)(v54 + 0x14c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18875f8,*(unsigned int *)(v54 + 0x158),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_185c4b8,*(unsigned int *)(v54 + 0x150),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1859428,*(unsigned long *)(v54 + 0x160),*(unsigned long *)(v54 + 0x168),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1878e18,*(unsigned int *)(v54 + 0x170),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1892db0,*(unsigned int *)(v54 + 0x174),0);
  v1 = dat_1857ef8;
  v56 = *v53;
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v5 = sub_fbbd68(*(int8 *)(v54 + 0x390),0,*dat_1857ef8);
  if (!v5)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_1885d78,*(unsigned long *)(v5 + 0x10),*(unsigned long *)(v5 + 0x18),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v6 = sub_fbbd68(*(int8 *)(v54 + 0x390),3,*v1);
  if (!v6)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_189a598,*(unsigned long *)(v6 + 0x10),*(unsigned long *)(v6 + 0x18),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v7 = sub_fbbd68(*(int8 *)(v54 + 0x390),1,*v1);
  if (!v7)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_186dfe0,*(unsigned long *)(v7 + 0x10),*(unsigned long *)(v7 + 0x18),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v8 = sub_fbbd68(*(int8 *)(v54 + 0x390),2,*v1);
  if (!v8)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_189f330,*(unsigned long *)(v8 + 0x10),*(unsigned long *)(v8 + 0x18),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v9 = sub_fbbd68(*(int8 *)(v54 + 0x390),4,*v1);
  if (!v9)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_185d118,*(unsigned long *)(v9 + 0x10),*(unsigned long *)(v9 + 0x18),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v10 = sub_fbbd68(*(int8 *)(v54 + 0x390),0,*v1);
  if (!v10)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_1885640,*(unsigned long *)(v10 + 0x20),*(unsigned long *)(v10 + 0x28),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v11 = sub_fbbd68(*(int8 *)(v54 + 0x390),3,*v1);
  if (!v11)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_187e4f8,*(unsigned long *)(v11 + 0x20),*(unsigned long *)(v11 + 0x28),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v12 = sub_fbbd68(*(int8 *)(v54 + 0x390),1,*v1);
  if (!v12)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_18825c8,*(unsigned long *)(v12 + 0x20),*(unsigned long *)(v12 + 0x28),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v13 = sub_fbbd68(*(int8 *)(v54 + 0x390),2,*v1);
  if (!v13)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_1864310,*(unsigned long *)(v13 + 0x20),*(unsigned long *)(v13 + 0x28),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v14 = sub_fbbd68(*(int8 *)(v54 + 0x390),4,*v1);
  if (!v14)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a240(v56,*dat_18a9e68,*(unsigned long *)(v14 + 0x20),*(unsigned long *)(v14 + 0x28),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v15 = sub_fbbd68(*(int8 *)(v54 + 0x390),0,*v1);
  if (!v15)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_185f748,*(unsigned int *)(v15 + 0x34),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v16 = sub_fbbd68(*(int8 *)(v54 + 0x390),3,*v1);
  if (!v16)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_188d160,*(unsigned int *)(v16 + 0x34),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v17 = sub_fbbd68(*(int8 *)(v54 + 0x390),1,*v1);
  if (!v17)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_185c290,*(unsigned int *)(v17 + 0x34),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v18 = sub_fbbd68(*(int8 *)(v54 + 0x390),2,*v1);
  if (!v18)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_1878360,*(unsigned int *)(v18 + 0x34),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v19 = sub_fbbd68(*(int8 *)(v54 + 0x390),4,*v1);
  if (!v19)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_18955d0,*(unsigned int *)(v19 + 0x34),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v20 = sub_fbbd68(*(int8 *)(v54 + 0x390),0,*v1);
  if (!v20)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_188a4e8,*(unsigned int *)(v20 + 0x30),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v21 = sub_fbbd68(*(int8 *)(v54 + 0x390),3,*v1);
  if (!v21)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_18996d8,*(unsigned int *)(v21 + 0x30),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v22 = sub_fbbd68(*(int8 *)(v54 + 0x390),1,*v1);
  if (!v22)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_18939d8,*(unsigned int *)(v22 + 0x30),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v23 = sub_fbbd68(*(int8 *)(v54 + 0x390),2,*v1);
  if (!v23)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_1877390,*(unsigned int *)(v23 + 0x30),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v24 = sub_fbbd68(*(int8 *)(v54 + 0x390),4,*v1);
  if (!v24)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_1884358,*(unsigned int *)(v24 + 0x30),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v25 = sub_fbbd68(*(int8 *)(v54 + 0x390),0,*v1);
  if (!v25)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_187d0d0,*(unsigned int *)(v25 + 0x38),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v26 = sub_fbbd68(*(int8 *)(v54 + 0x390),3,*v1);
  if (!v26)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_18822c8,*(unsigned int *)(v26 + 0x38),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v27 = sub_fbbd68(*(int8 *)(v54 + 0x390),1,*v1);
  if (!v27)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_189a5f8,*(unsigned int *)(v27 + 0x38),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v28 = sub_fbbd68(*(int8 *)(v54 + 0x390),2,*v1);
  if (!v28)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_185b018,*(unsigned int *)(v28 + 0x38),0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x390))
    sub_11bd7bc(); // no-return
  v29 = sub_fbbd68(*(int8 *)(v54 + 0x390),4,*v1);
  if (!v29)
    sub_11bd7bc(); // no-return
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59f50(v56,*dat_18979a0,*(unsigned int *)(v29 + 0x38),0);
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1868fb8,*(char *)(v54 + 0x3d8) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1889a78,*(unsigned int *)(v54 + 0x3dc),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1889bd8,*(unsigned int *)(v54 + 0x3e0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186f770,*(unsigned int *)(v54 + 0x3e4),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18b09a8,*(unsigned int *)(v54 + 1000),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_185c888,*(unsigned int *)(v54 + 0x3ec),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_186b7a8,*(char *)(v54 + 0x451) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1879890,*(char *)(v54 + 0x452) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18b0c70,*(char *)(v54 + 0x453) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18a84e8,*(char *)(v54 + 0x450) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_187b558,*(char *)(v54 + 0x454) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18695c0,*(char *)(v54 + 0x455) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_189fcd8,*(char *)(v54 + 0x456) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1857da0,*(char *)(v54 + 0x457) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18997a0,*(char *)(v54 + 0x458) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1865bf0,*(char *)(v54 + 0x459) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1896a40,*(char *)(v54 + 0x45a) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18b1090,*(char *)(v54 + 0x45b) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1861950,*(char *)(v54 + 0x45c) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_189c128,*(char *)(v54 + 0x45e) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18733a8,*(char *)(v54 + 0x45f) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1871fa0,*(char *)(v54 + 0x45d) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18896b0,*(char *)(v54 + 0x460) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1893d68,*(unsigned int *)(v54 + 0x464),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18a8f00,*(unsigned int *)(v54 + 0x468),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18687b0,*(unsigned int *)(v54 + 0x46c),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18806f0,*(char *)(v54 + 0x461) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1879f60,*(char *)(v54 + 0x462) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18838c0,*(char *)(v54 + 0x470) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1873af0,*(unsigned int *)(v54 + 0x3f0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1863dd8,*(unsigned int *)(v54 + 0x3f4),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_185ea20,*(unsigned int *)(v54 + 0x3f8),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186af80,*(unsigned int *)(v54 + 0x424),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_189ae80,*(unsigned int *)(v54 + 0x410),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1868c58,*(unsigned int *)(v54 + 0x414),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18a0020,*(unsigned int *)(v54 + 0x418),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186e048,*(unsigned int *)(v54 + 0x41c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_188f1a0,*(unsigned int *)(v54 + 0x420),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1882d60,*(unsigned int *)(v54 + 0x3fc),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1856490,*(unsigned int *)(v54 + 0x400),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18b26f0,*(unsigned int *)(v54 + 0x404),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186b028,*(unsigned int *)(v54 + 0x408),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1876f80,*(unsigned int *)(v54 + 0x40c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186fd00,*(unsigned int *)(v54 + 0x42c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186ea80,*(unsigned int *)(v54 + 0x428),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1895278,*(unsigned int *)(v54 + 0x430),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1868f30,*(unsigned int *)(v54 + 0x434),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1882b50,*(unsigned int *)(v54 + 0x438),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18562b0,*(unsigned int *)(v54 + 0x43c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1889688,*(unsigned int *)(v54 + 0x440),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1886bf8,*(unsigned int *)(v54 + 0x444),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1870108,*(unsigned int *)(v54 + 0x448),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_187b4d8,*(unsigned int *)(v54 + 0x44c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18a3c28,*(unsigned int *)(v54 + 0x474),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1899ad8,*(unsigned int *)(v54 + 0x3c8),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1878a38,*(unsigned int *)(v54 + 0x3cc),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186db00,*(unsigned int *)(v54 + 0x3d4),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1893710,*(unsigned int *)(v54 + 0x3d0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a708(*v53,*dat_186d630,*(unsigned long *)(v54 + 0x478),0);
  v56 = *v53;
  v57 = *(unsigned long *)(v54 + 0x480);
  v52 = *(int8 *)(*v83 + 0xa0);
  v66 = *dat_18606d0;
  if (!*(int8 *)(v52 + 0x98)) {
    v73 = *dat_1875858;
    v30 = sub_11ca368(*dat_18969b8);
    sub_c10cd8(v30,0,v73,*dat_18a1d68);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0x98) = v30;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4f870(v56,v66,v57,*(unsigned long *)(v52 + 0x98),*dat_18ad068);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  v31 = sub_83883c(0,*(unsigned long *)(v54 + 0x488),0);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59e68(v56,*dat_1859ae8,v31,0);
  v56 = *v53;
  v32 = sub_81fa10(0,*(unsigned long *)(v54 + 0x490),0);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59edc(v56,*dat_185c078,v32,0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a1cc(*v53,*dat_18a4708,*(unsigned long *)(v54 + 0x498),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a1cc(*v53,*dat_1878040,*(unsigned long *)(v54 + 0x4a0),0);
  v56 = *v53;
  v58 = *(unsigned long *)(v54 + 0x4a8);
  v74 = *(int8 *)(*(int8 *)(*v83 + 0xa0) + 0xa0);
  v67 = *dat_185e1c8;
  if (!v74) {
    v75 = *dat_188eac0;
    v33 = sub_11ca368(*dat_1881ce8);
    sub_c109b0(v33,0,v75,*dat_189d828);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xa0) = v33;
    v74 = *(int8 *)(*(int8 *)(*v83 + 0xa0) + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4f610(v56,v67,v58,v74,*dat_1866c30);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  v63 = *(unsigned long *)(v54 + 0x4b0);
  v52 = *(int8 *)(*v83 + 0xa0);
  v68 = *dat_18627e8;
  if (!*(int8 *)(v52 + 0xa8)) {
    v76 = *dat_1882e68;
    v34 = sub_11ca368(*dat_186e308);
    sub_c10cd8(v34,0,v76,*dat_186f6f0);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xa8) = v34;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4e9f4(v56,v68,v63,*(unsigned long *)(v52 + 0xa8),*dat_18864e0);
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18555b8,*(unsigned int *)(v54 + 0x4b8),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a840(*v53,*dat_18962c0,*(unsigned long *)(v54 + 0x4c0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186b258,*(unsigned int *)(v54 + 0x4c8),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18933c0,*(unsigned int *)(v54 + 0x178),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1881410,*(unsigned int *)(v54 + 0x17c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1855210,*(unsigned int *)(v54 + 0x180),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_187dfa0,*(unsigned int *)(v54 + 0x184),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18acac8,*(char *)(v54 + 0x4cd) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1889a88,*(char *)(v54 + 0x4ce) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_188f858,*(unsigned int *)(v54 + 0x4d0),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1863268,*(char *)(v54 + 0x4d4) != '\0',0);
  v56 = *v53;
  v35 = sub_7df1f0(0,*(unsigned long *)(v54 + 0x4d8),0);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a59e68(v56,*dat_185e500,v35,0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1872178,*(unsigned int *)(v54 + 0x4e0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1866d10,*(unsigned int *)(v54 + 0x4e4),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18656b8,*(unsigned int *)(v54 + 0x4e8),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1881d10,*(unsigned long *)(v54 + 0x4f0),*(unsigned long *)(v54 + 0x4f8),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1857408,*(unsigned long *)(v54 + 0x500),*(unsigned long *)(v54 + 0x508),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_188f3a8,*(unsigned long *)(v54 + 0x510),*(unsigned long *)(v54 + 0x518),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1894c98,*(unsigned long *)(v54 + 0x520),*(unsigned long *)(v54 + 0x528),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1888028,*(unsigned int *)(v54 + 0x18c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18a7050,*(unsigned int *)(v54 + 0x188),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18a54f0,*(char *)(v54 + 0x548) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18b26b8,*(char *)(v54 + 0x549) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1898c08,*(unsigned long *)(v54 + 0x550),*(unsigned long *)(v54 + 0x558),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_189e9c0,*(unsigned int *)(v54 + 0x560),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_189c698,*(unsigned int *)(v54 + 0x564),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1891cb0,*(unsigned long *)(v54 + 0x398),*(unsigned long *)(v54 + 0x3a0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_1897ae8,*(unsigned long *)(v54 + 0x3a8),*(unsigned long *)(v54 + 0x3b0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_186c700,*(unsigned int *)(v54 + 0x3b8),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18a1068,*(char *)(v54 + 0x3bc) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_189eac8,*(unsigned int *)(v54 + 0x3c0),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18ab4d0,*(char *)(v54 + 0x4cc) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1891658,*(char *)(v54 + 0x530) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_185e8f0,*(unsigned long *)(v54 + 0x538),*(unsigned long *)(v54 + 0x540),0);
  if (!*(int8 *)(v54 + 0x10))
    sub_11bd7bc(); // no-return
  sub_aaede4(*(int8 *)(v54 + 0x10));
  if (!*(int8 *)(v54 + 0x18))
    sub_11bd7bc(); // no-return
  sub_78e274(*(int8 *)(v54 + 0x18));
  if (!*(int8 *)(v54 + 0x20))
    sub_11bd7bc(); // no-return
  sub_a0fb98(*(int8 *)(v54 + 0x20));
  v56 = *v53;
  v36 = (int8 *)sub_11ca2c8(*dat_18893b0,(unsigned int *)(v54 + 0x134));
  if (!v36)
    sub_11bd7bc(); // no-return
  v37 = (**(code **)(*v36 + 0x140))(v36,*(unsigned long *)(*v36 + 0x148));
  if (!v36)
    sub_11bd7bc(); // no-return
  *(unsigned int *)(v54 + 0x134) = *(unsigned int *)sub_11ca788(v36);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a1cc(v56,*dat_1888080,v37,0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_189a888,*(char *)(v54 + 0x138) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a7d8(*v53,*dat_1896f80,*(unsigned long *)(v54 + 0x588),0);
  v56 = *v53;
  v59 = *(unsigned long *)(v54 + 0x570);
  v52 = *(int8 *)(*v83 + 0xa0);
  v69 = *dat_1889470;
  if (!*(int8 *)(v52 + 0xb0)) {
    v77 = *dat_1857528;
    v38 = sub_11ca368(*dat_18acc90);
    sub_c10cd8(v38,0,v77,*dat_18565c8);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xb0) = v38;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4f870(v56,v69,v59,*(unsigned long *)(v52 + 0xb0),*dat_18aca80);
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_185f1e8,*(unsigned int *)(v54 + 0x578),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1899e00,*(unsigned int *)(v54 + 0x57c),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1864e78,*(unsigned int *)(v54 + 0x580),0);
  if (!*(int8 *)(v54 + 0x28))
    sub_11bd7bc(); // no-return
  sub_8858f4(*(int8 *)(v54 + 0x28),*v53,0);
  if (!*(int8 *)(v54 + 0x30))
    sub_11bd7bc(); // no-return
  sub_aae618(*(int8 *)(v54 + 0x30),*v53,0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1869c30,*(char *)(v54 + 0x590) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_1895ed8,*(unsigned int *)(v54 + 0x594),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1882a10,*(char *)(v54 + 0x598) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18a0cb0,*(char *)(v54 + 0x599) != '\0',0);
  v56 = *v53;
  v60 = *(unsigned long *)(v54 + 0x5a0);
  v52 = *(int8 *)(*v83 + 0xa0);
  v70 = *dat_187d6e8;
  if (!*(int8 *)(v52 + 0xb8)) {
    v78 = *dat_1886bb8;
    v39 = sub_11ca368(*dat_18a8540);
    sub_c10cd8(v39,0,v78,*dat_18911f8);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xb8) = v39;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4f870(v56,v70,v60,*(unsigned long *)(v52 + 0xb8),*dat_18942c8);
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a840(*v53,*dat_186b760,*(unsigned long *)(v54 + 0x5a8),0);
  v56 = *v53;
  v61 = *(unsigned long *)(v54 + 0x5b8);
  v52 = *(int8 *)(*v83 + 0xa0);
  v71 = *dat_18a4758;
  if (!*(int8 *)(v52 + 0xc0)) {
    v79 = *dat_18a6d48;
    v40 = sub_11ca368(*dat_1873830);
    sub_c10cd8(v40,0,v79,*dat_189ed90);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xc0) = v40;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4e9f4(v56,v71,v61,*(unsigned long *)(v52 + 0xc0),*dat_188e8d0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x5c0))
    sub_11bd7bc(); // no-return
  v41 = sub_f93468(*(int8 *)(v54 + 0x5c0),*dat_1863758);
  v3 = dat_18ae1e8;
  v42 = sub_11ca368(*dat_18ae1e8);
  sub_10ac57c(v42,v41,*dat_189ca90);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a840(v56,*dat_18a4988,v42,0);
  v2 = dat_189e238;
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x5c0))
    sub_11bd7bc(); // no-return
  v43 = sub_f934cc(*(int8 *)(v54 + 0x5c0),*dat_189e238);
  v52 = *(int8 *)(*v83 + 0xa0);
  v64 = *dat_187d558;
  if (!*(int8 *)(v52 + 0xd0)) {
    v80 = *dat_188c408;
    v44 = sub_11ca368(*dat_18a6ae0);
    sub_f1a600(v44,0,v80,*dat_185a690);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xd0) = v44;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  v4 = dat_18affc8;
  v45 = sub_9927a4(0,v43,*(unsigned long *)(v52 + 0xd0),*dat_18affc8);
  v46 = sub_11ca368(*v3);
  sub_10ac57c(v46,v45,*dat_189ca90);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a840(v56,v64,v46,0);
  v56 = *v53;
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x5c0))
    sub_11bd7bc(); // no-return
  v47 = sub_f934cc(*(int8 *)(v54 + 0x5c0),*v2);
  v52 = *(int8 *)(*v83 + 0xa0);
  v65 = *dat_18a1530;
  if (!*(int8 *)(v52 + 0xd8)) {
    v81 = *dat_1880820;
    v48 = sub_11ca368(*dat_18a6ae0);
    sub_f1a600(v48,0,v81,*dat_185a690);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 0xd8) = v48;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  v49 = sub_9927a4(0,v47,*(unsigned long *)(v52 + 0xd8),*v4);
  v50 = sub_11ca368(*v3);
  sub_10ac57c(v50,v49,*dat_189ca90);
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_a5a840(v56,v65,v50,0);
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18a8e30,*(char *)(v54 + 0x5c8) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1871620,*(char *)(v54 + 0x5c9) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_1873460,*(char *)(v54 + 0x5ca) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_185a878,*(char *)(v54 + 0x5cb) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_186be08,*(char *)(v54 + 0x5cc) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18812a0,*(char *)(v54 + 0x5cd) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18750a0,*(char *)(v54 + 0x5ce) != '\0',0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a5a240(*v53,*dat_18816b8,*(unsigned long *)(v54 + 0x5f0),*(unsigned long *)(v54 + 0x5f8),0);
  if (!*(int8 *)(v54 + 0x5d8))
    sub_11bd7bc(); // no-return
  sub_862410(*(int8 *)(v54 + 0x5d8));
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_18b19d0,*(unsigned int *)(v54 + 0x5d0),0);
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_187eae8,*(unsigned int *)(v54 + 0x5e0),0);
  v56 = *v53;
  v62 = *(unsigned long *)(v54 + 0x5e8);
  v52 = *(int8 *)(*v83 + 0xa0);
  v72 = *dat_1873318;
  if (!*(int8 *)(v52 + 200)) {
    v82 = *dat_18558a8;
    v51 = sub_11ca368(*dat_18a5f68);
    sub_c10cd8(v51,0,v82,*dat_186e650);
    *(unsigned long *)(*(int8 *)(*v83 + 0xa0) + 200) = v51;
    v52 = *(int8 *)(*v83 + 0xa0);
  }
  if (!v56)
    sub_11bd7bc(); // no-return
  sub_b4e9f4(v56,v72,v62,*(unsigned long *)(v52 + 200),*dat_1884c08);
  if (!v54)
    sub_11bd7bc(); // no-return
  if (!*(int8 *)(v54 + 0x600))
    sub_11bd7bc(); // no-return
  sub_6a5f74(*(int8 *)(v54 + 0x600));
  if (!*(int8 *)(v54 + 0x38))
    sub_11bd7bc(); // no-return
  sub_67c4cc(*(int8 *)(v54 + 0x38));
  if (!*(int8 *)(v54 + 0x608))
    sub_11bd7bc(); // no-return
  sub_6c0be8(*(int8 *)(v54 + 0x608));
  if (!*v53)
    sub_11bd7bc(); // no-return
  sub_a59f50(*v53,*dat_188a988,*(unsigned int *)(v54 + 0x610),0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_189c428,*(char *)(v54 + 0x614) != '\0',0);
  if (!(void *)*v53)
    sub_11bd7bc(); // no-return
  sub_a5a12c((void *)*v53,*dat_18707c0,*(char *)(v54 + 0x615) != '\0',0); // tail-call
}

