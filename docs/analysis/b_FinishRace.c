void sub_7d67d0(struct_0 *a0) // return-dupe
{
  char v1; // w22
  long *v2; // ram 0x185fc38 | x19
  long *v3; // ram 0x186cbf8 | x20
  long *v4; // ram 0x1895f80 | x20
  long *v5; // ram 0x1899ba0 | x23
  long *v6; // ram 0x18a23b0 | x20
  unsigned int v7; // s0 | stack - 0x58
  unsigned long v8; // stack - 0x50
  unsigned long v9; // stack - 0x48
  unsigned int v10; // stack - 0x54 | w0
  long v11; // x0
  long v12; // x0 | x20
  long v13; // x0 | x20
  long v14; // x0 | x20
  long v15; // x0
  long v16; // x0 | x20
  long v17; // x0 | x20
  unsigned long v18; // x0 | x20
  unsigned long v19; // x0 | x20
  long v20; // x0 | x19
  long v21; // x0 | x19
  unsigned long v22; // x0 | x19
  long v23; // x0 | x19
  unsigned long v24; // x0 | x19
  long v25; // x0 | x20
  long v26; // x0 | x19
  long *v27; // x0 | x19
  long v28; // x0 | x19
  long v29; // x0 | x20
  long v30; // x0 | x19
  long v31; // x0
  long *v32; // x0 | x20
  long v33; // x0
  long v34; // x0 | x21
  unsigned long v35; // x0 | x21
  long v36; // x0 | x22
  unsigned long *v37; // x0
  long v38; // x0 | x19
  long v39; // x0 | x19
  unsigned long v40; // x0 | x20
  unsigned long v41; // x0 | x21
  long v42; // x0 | x19
  long v43; // x0 | x20
  long v44; // x0 | x20
  unsigned long v45; // x0 | x20
  long v46; // x0
  long v47; // x0
  long v48; // x1
  long v49; // x1
  long v50; // x8
  long v51; // x0 | x8
  long v52; // x8
  long v53; // x8
  long v54; // x8
  int *v55; // x10
  unsigned long v56; // x11
  long v57; // x19
  long v58; // x19
  long v59; // x19
  long v60; // x19
  long v61; // x19
  unsigned long v62; // x19
  long v63; // x19
  long v64; // x20
  long v65; // x20
  unsigned long v66; // x20
  unsigned long v67; // x20
  
  if (!(dat_195f24b & 1)) {
    sub_11951ec(*dat_1883cd0);
    dat_195f24b = 1;
  }
  v10 = 0;
  v11 = *dat_187ecd8;
  if ((*(unsigned char *)(v11 + 0x10a) & 1) && (!*(int *)(v11 + 0xbc)))
    sub_11a71d4(v11);
  sub_11290c8(sub_8ffe3c(0,0),0,0);
  sub_11291ec(sub_8ffd60(0,0),0,0);
  v64 = **(long **)(*dat_1895aa0 + 0xa0);
  if (!v64)
    sub_11bd7bc();
  v65 = *(long *)(v64 + 0x78);
  if (!v65)
    sub_11bd7bc();
  sub_89d0c8(v65,0);
  if (**(long **)(*dat_18775c0 + 0xa0))
    sub_7d707c(**(long **)(*dat_18775c0 + 0xa0),0);
  v12 = sub_854be4(0,0);
  if (!v12)
    sub_11bd7bc();
  if (sub_854c88(v12,0)) {
    v13 = sub_854be4(0,0);
    if (!v13)
      sub_11bd7bc();
    sub_855d28(v13,0);
  }
  a0->field_0x2c = 0;
  v14 = sub_71ff14(0,0);
  if (!v14)
    sub_11bd7bc();
  sub_720e54(v14,*dat_1872d90,0);
  v5 = dat_1899ba0;
  v66 = a0->field_0x20;
  v15 = *dat_1899ba0;
  if ((*(unsigned char *)(v15 + 0x10a) & 1) && (!*(int *)(v15 + 0xbc)))
    sub_11a71d4(v15);
  if (sub_111e820(0,v66,0,0) & 1) {
    v57 = a0->field_0x20;
    v16 = sub_854be4(0,0);
    if (!v16)
      sub_11bd7bc();
    v17 = sub_854c88(v16,0);
    if (!v17)
      sub_11bd7bc();
    v7 = sub_61240c(v17,0);
    v18 = sub_11ca2c8(*dat_1883a58,&v7);
    v50 = *dat_1874568;
    if ((*(unsigned char *)(v50 + 0x10a) & 1) && (!*(int *)(v50 + 0xbc)))
      sub_11a71d4(v50);
    v19 = sub_ccefbc(0,*dat_185c018,v18,0);
    if (!v57)
      sub_11bd7bc();
    sub_b711cc(v57,v19,0);
  }
  v4 = dat_1895f80;
  v58 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v58)
    sub_11bd7bc();
  v20 = sub_89c9c4(v58,0);
  if (!v20)
    sub_11bd7bc();
  if (!(sub_8a20ac(v20,0) & 1)) {
    v59 = **(long **)(*v4 + 0xa0);
    if (!v59)
      sub_11bd7bc();
    v28 = sub_89c9c4(v59,0);
    if (!v28)
      sub_11bd7bc();
    if (!*(char *)(v28 + 0x5d)) {
      sub_7d735c();
      goto label_7d6fe0;
    }
    v59 = **(long **)(*v4 + 0xa0);
    if (!v59)
      sub_11bd7bc();
    v29 = sub_89c9c4(v59,0);
    if (!v29)
      sub_11bd7bc();
    v30 = sub_8a0778(v29,0);
    if (!v30)
      sub_11bd7bc();
    v60 = *(long *)(v30 + 0xa8);
    if (v60) {
      if (!v29)
        sub_11bd7bc();
      if (*(char *)(v29 + 0x5d)) {
        v31 = *dat_18a64c0;
        if ((*(unsigned char *)(v31 + 0x10a) & 1) && (!*(int *)(v31 + 0xbc)))
          sub_11a71d4(v31);
        if (sub_876510(0,0)) goto label_7d6e20;
      }
      v32 = (long *)sub_11ca368(*dat_186c478);
      sub_7ebca4(v32,0);
      v33 = *dat_1875c18;
      if ((*(unsigned char *)(v33 + 0x10a) & 1) && (!*(int *)(v33 + 0xbc)))
        sub_11a71d4(v33);
      v34 = sub_6636e0(0,0);
      if (!v34)
        sub_11bd7bc();
      v35 = sub_669a98(v34,0);
      v53 = *dat_186a7a0;
      if ((*(unsigned char *)(v53 + 0x10a) & 1) && (!*(int *)(v53 + 0xbc)))
        sub_11a71d4(v53);
      v36 = sub_8b5b74(0,0);
      if (!v36)
        sub_11bd7bc();
      v1 = *(char *)(v36 + 0x10);
      if (!v32)
        sub_11bd7bc();
      v54 = *v32;
      if (*(unsigned short *)(v54 + 0x102)) {
        v56 = 0;
        v55 = (int *)(*(long *)(v54 + 0x98) + 8);
        do {
          if (*(long *)&v55[-2] == *dat_189f788) {
            v37 = (unsigned long *)(v54 + (*v55 + 10U) * 0x10UL + 0x110);
            goto label_7d6e04;
          }
          v56 += 1;
          v55 = &v55[4];
        } while (v56 < *(unsigned short *)(v54 + 0x102));
      }
      v37 = (unsigned long *)sub_118e4b4(v32,*dat_189f788,10);
label_7d6e04:
      (*(void (*)(long *,unsigned long,long,bool,unsigned long))*v37)(v32,v35,v60,v1 != '\0',v37[1]);
    }
label_7d6e20:
    v38 = sub_854be4(0,0);
    if (!v38)
      sub_11bd7bc();
    v39 = sub_854c88(v38,0);
    v53 = *dat_186a7a0;
    if ((*(unsigned char *)(v53 + 0x10a) & 1) && (!*(int *)(v53 + 0xbc)))
      sub_11a71d4(v53);
    v40 = sub_8b5b74(0,0);
    v41 = sub_8b986c(0,0);
    if (!v39)
      sub_11bd7bc();
    sub_6168ec(v39,v40,v41,0);
    v42 = sub_11ca368(*dat_1883408);
    sub_1007b74(v42,*dat_189c9e8);
    v43 = sub_854be4(0,0);
    if (!v43)
      sub_11bd7bc();
    v44 = sub_854c88(v43,0);
    if (!v44)
      sub_11bd7bc();
    v10 = sub_611184(v44,0);
    v45 = sub_d31d78(&v10,0);
    if (!v42)
      sub_11bd7bc();
    sub_1009e0c(v42,0x11c,v45,*dat_1879f00);
    sub_9222b4(0,4,v42,0);
    v46 = *dat_1861020;
    if ((*(unsigned char *)(v46 + 0x10a) & 1) && (!*(int *)(v46 + 0xbc)))
      sub_11a71d4(v46);
    sub_8b8324(0,0);
    goto label_7d6fe0;
  }
  if (!(sub_5e9fac(0,0) & 1)) goto label_7d6fe0;
  v21 = sub_5ebf20(0,0);
  if (!v21)
    sub_11bd7bc();
  v22 = sub_5ec18c(v21,0);
  v51 = *v5;
  if ((*(unsigned char *)(v51 + 0x10a) & 1) && (!*(int *)(v51 + 0xbc)))
    sub_11a71d4(v51);
  if (!(sub_111d060(0,v22,0,0) & 1)) {
    v23 = sub_5ebf20(0,0);
    if (!v23)
      sub_11bd7bc();
    v24 = sub_5ec18c(v23,0);
    v25 = sub_5ebf20(0,0);
    if (!v25)
      sub_11bd7bc();
    v51 = *v5;
    v67 = *(unsigned long *)(v25 + 0x18);
    if ((*(unsigned char *)(v51 + 0x10a) & 1) && (!*(int *)(v51 + 0xbc)))
      sub_11a71d4(v51);
    if (!(sub_111d060(0,v24,v67,0) & 1)) goto label_7d6fe0;
    v26 = sub_5ebf20(0,0);
    if (!v26)
      sub_11bd7bc();
    v27 = (long *)sub_5ec18c(v26,0);
    v3 = dat_186cbf8;
    if (v27) { // branch-flip
      v52 = *v27;
      v48 = *dat_186cbf8;
      if ((*(unsigned char *)(v52 + 0x104) < *(unsigned char *)(v48 + 0x104)) || (*(long *)(*(long *)(v52 + 0xb0) + *(unsigned char *)(v48 + 0x104) * 8UL + -8) != v48)) {
        sub_11e6aa0(&v8,*(unsigned long *)(v52 + 0x30),v48);
        sub_11bd6a0(sub_11be374(v8),0);
        sub_12158c4(&v8);
        sub_11bd7bc();
      }
      v52 = *v27;
      v49 = *v3;
      if ((*(unsigned char *)(v52 + 0x104) < *(unsigned char *)(v49 + 0x104)) || (*(long *)(*(long *)(v52 + 0xb0) + *(unsigned char *)(v49 + 0x104) * 8UL + -8) != v49)) {
        sub_11e6aa0(&v9,*(unsigned long *)(v52 + 0x30),v49);
        sub_11bd6a0(sub_11be374(v9),0);
        sub_12158c4(&v9);
        v27 = NULL; // crossjump-dupe
      }
    }
    else {
      sub_11bd7bc();
      v27 = NULL;
    }
    if (!(sub_5ea69c(v27,0) & 1)) goto label_7d6fe0;
  }
  sub_7d7274();
  v2 = dat_185fc38;
  v47 = *dat_185fc38;
  if ((*(unsigned char *)(v47 + 0x10a) & 1) && (!*(int *)(v47 + 0xbc))) {
    sub_11a71d4(v47);
    v47 = *v2;
  }
  v61 = **(long **)(v47 + 0xa0);
  if (!v61)
    sub_11bd7bc();
  sub_89e8e0(v61,0);
label_7d6fe0:
  v6 = dat_18a23b0;
  v51 = *v5;
  v62 = **(unsigned long **)(*dat_18a23b0 + 0xa0);
  if ((*(unsigned char *)(v51 + 0x10a) & 1) && (!*(int *)(v51 + 0xbc)))
    sub_11a71d4(v51);
  if (!(sub_111e820(0,v62,0,0) & 1))
    return;
  v63 = **(long **)(*v6 + 0xa0);
  if (!v63)
    sub_11bd7bc();
  sub_89f318(v63,0);
}
