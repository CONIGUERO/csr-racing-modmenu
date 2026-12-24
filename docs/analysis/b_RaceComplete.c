void sub_7d95ec(struct_0 *a0) // return-dupe x2, ternary x2
{
  unsigned int *v1; // x8 | x9
  unsigned int v2; // w21
  unsigned int v3; // w21
  unsigned int v4; // w21
  unsigned int v5; // w23
  unsigned int v6; // w23
  unsigned int v7; // w23
  unsigned int v8; // w20
  unsigned char v9; // w10
  char v10; // w21
  unsigned char v11; // w23
  unsigned int v12; // s0 | s10 | s9
  unsigned int v13; // s0 | s10 | s9
  unsigned long *v14; // ram 0x1879f00 | x23
  unsigned long *v15; // ram 0x187b298 | x27
  long *v16; // ram 0x187ff20 | x20
  long *v17; // ram 0x1895f80 | x24
  unsigned int v18; // s0 | stack - 0x84
  unsigned int v19; // stack - 0x88 | w0
  unsigned int v20; // w0 | w21
  unsigned int v21; // w0 | w22
  unsigned int v22; // w0 | w20
  long v23; // x0 | x19
  long v24; // x0 | x19
  long v25; // x0 | x19
  long *v26; // x0 | x19
  long v27; // x0 | x19
  long v28; // x0 | x19
  long v29; // x0 | x19 | x25 | x28
  long v30; // x0 | x21
  unsigned long v31; // x0
  long v32; // x0 | x21
  long v33; // x0 | x21
  long v34; // x0 | x21
  long v35; // x0 | x21
  long v36; // x0 | x22
  long v37; // x0 | x22
  long v38; // x0 | x22
  long v39; // x0 | x21
  long v40; // x0 | x21
  long v41; // x0
  long v42; // x0 | x21
  void *v43; // x0 | x21
  long v44; // x0 | x22
  long v45; // x0 | x21
  long v46; // x0 | x22
  unsigned long v47; // x0 | x22
  unsigned long v48; // x0 | x22
  unsigned long v49; // x0 | x22
  unsigned long v50; // x0 | x22
  unsigned long v51; // x0 | x22
  unsigned long v52; // x0 | x22
  unsigned long v53; // x0 | x22
  unsigned long v54; // x0 | x22
  unsigned long v55; // x0 | x22
  unsigned long v56; // x0 | x22
  unsigned long v57; // x0 | x22
  unsigned long v58; // x0 | x22
  long v59; // x0 | x22
  long v60; // x0 | x22
  long v61; // x0 | x22
  long v62; // x0 | x22
  long v63; // x0 | x21
  long v64; // x0 | x21
  long v65; // x0 | x22
  long v66; // x0 | x21
  long v67; // x0 | x23
  long v68; // x0 | x23
  long v69; // x0 | x20
  long v70; // x0
  long v71; // x0 | x20
  long v72; // x0 | x20
  long v73; // x0
  unsigned long v74; // x1
  long v75; // x8
  long v76; // x19
  long v77; // x19
  long v78; // x19
  long v79; // x19 | x20 | x21
  long v80; // x19 | x21 | x22
  unsigned char v81; // ram 0x10 | w21
  unsigned char v82; // ram 0x4e | w21
  long v83; // x0 | x21 | x22 | x23
  long v84; // x21 | x22
  long v85; // x22
  long v86; // x23
  long v87; // x23
  int *v88; // x26
  unsigned int v89; // s0 | w21
  unsigned int v90; // s0 | s8
  float v91; // s0 | s8
  unsigned int v92; // s0
  float v93; // s8
  unsigned int v94; // s8
  float v95; // s8
  
  if (!(dat_195f25e & 1)) {
    sub_11951ec(*dat_1879180);
    dat_195f25e = 1;
  }
  v19 = 0;
  v18 = 0;
  v76 = a0->field_0x18;
  if (!v76)
    sub_11bd7bc();
  v77 = *(long *)(v76 + 0x10);
  if (!v77)
    sub_11bd7bc();
  v23 = sub_89dbac(v77,0);
  if (!v23)
    sub_11bd7bc();
  sub_89e6e8(v23,*dat_1872d90,0);
  v17 = dat_1895f80;
  v78 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v78)
    sub_11bd7bc();
  v24 = sub_89c9c4(v78,0);
  if (!v24)
    sub_11bd7bc();
  if (sub_8a1460(v24,0) & 1) { // branch-flip
label_7d970c:
    v80 = **(long **)(*dat_18af978 + 0xa0);
    if (!v80)
      sub_11bd7bc();
    v26 = (long *)sub_848cb0(v80,0);
    if (v26) {
      v9 = *(unsigned char *)(*dat_185f0f8 + 0x104);
      if (((v9 <= *(unsigned char *)(*v26 + 0x104)) && (*(long *)(*(long *)(*v26 + 0xb0) + v9 * 8UL + -8) == *dat_185f0f8)) && (sub_77cd94(v26,0) & 1)) {
        v27 = sub_77d0c0(v26,0);
        if (!v27)
          sub_11bd7bc();
        v28 = sub_77dce8(v27,0);
        if (!v28)
          sub_11bd7bc();
        a0->field_0x48 = *(unsigned int *)(v28 + 0x10);
      }
    }
  }
  else {
    v79 = **(long **)(*v17 + 0xa0);
    if (!v79)
      sub_11bd7bc();
    v25 = sub_89c9c4(v79,0);
    if (!v25)
      sub_11bd7bc();
    if (sub_8a1698(v25,0) & 1) goto label_7d970c;
  }
  v29 = sub_11ca368(*dat_186cd60);
  sub_8b97ac(v29,0);
  v79 = **(long **)(*v17 + 0xa0);
  if (!v79)
    sub_11bd7bc();
  v30 = sub_89c9c4(v79,0);
  if (!v30)
    sub_11bd7bc();
  v31 = sub_8a1a00(v30,0);
  if (a0->field_0x38) { // branch-flip
    v89 = a0->field_0x44;
    v81 = sub_7da76c(((union { unsigned int from; float to; }){ .from = v89 }).to,v31,&a0->field_0x48,v31 & 0xffffffff) & 1;
  }
  else {
    v81 = 1;
  }
  if (v29) { // branch-flip
    *(unsigned char *)(v29 + 0x10) = v81;
    v89 = a0->field_0x44;
  }
  else {
    sub_11bd7bc();
    dat_10 = v81;
    v89 = a0->field_0x44;
    sub_11bd7bc();
  }
  *(unsigned int *)(v29 + 0x14) = v89;
  v79 = **(long **)(*v17 + 0xa0);
  if (!v79)
    sub_11bd7bc();
  v32 = sub_89c9c4(v79,0);
  if (!v32)
    sub_11bd7bc();
  v10 = *(char *)(v32 + 0x5c);
  v84 = a0->field_0x30;
  if (!v84)
    sub_11bd7bc();
  v1 = (unsigned int *)(v84 + 0x40);
  if (v10)
    v1 = (unsigned int *)(v84 + 0x44);
  v2 = *v1;
  if (!v29)
    sub_11bd7bc();
  *(unsigned int *)(v29 + 0x28) = v2;
  v83 = a0->field_0x20;
  if (!v83)
    sub_11bd7bc();
  *(unsigned int *)(v29 + 0x1c) = sub_7470a8(v83,0);
  v84 = a0->field_0x30;
  if (!v84)
    sub_11bd7bc();
  v33 = sub_6ff690(v84,0);
  if (!v33)
    sub_11bd7bc();
  if (!*(int *)(v33 + 0x18))
    sub_11bd6a0(sub_11be3a8(),0);
  v3 = *(unsigned int *)(v33 + 0x20);
  if (!v29)
    sub_11bd7bc();
  *(unsigned int *)(v29 + 0x2c) = v3;
  v84 = a0->field_0x30;
  if (!v84)
    sub_11bd7bc();
  v34 = sub_6ff690(v84,0);
  if (!v34)
    sub_11bd7bc();
  if (*(unsigned int *)(v34 + 0x18) <= 1)
    sub_11bd6a0(sub_11be3a8(),0);
  v4 = *(unsigned int *)(v34 + 0x24);
  if (!v29)
    sub_11bd7bc();
  *(unsigned int *)(v29 + 0x30) = v4;
  v83 = a0->field_0x20;
  if (!v83)
    sub_11bd7bc();
  v35 = sub_747138(v83,0);
  v80 = **(long **)(*dat_18af978 + 0xa0);
  if (!v80)
    sub_11bd7bc();
  v36 = sub_848b88(v80,0);
  if (!v36)
    sub_11bd7bc();
  v37 = sub_89da7c(v36,0);
  if (!v37)
    sub_11bd7bc();
  v15 = dat_187b298;
  v38 = sub_ad7bec(v37,*dat_187b298);
  v83 = a0->field_0x20;
  if (!v83)
    sub_11bd7bc();
  v90 = sub_7473b4(v83,0);
  if (!v29)
    sub_11bd7bc();
  *(unsigned int *)(v29 + 0x34) = v90;
  if (v35) { // branch-flip
    *(unsigned int *)(v29 + 0x38) = sub_7f5be4(v35,0);
    *(unsigned int *)(v29 + 0x3c) = sub_7f5c18(v35,0);
    *(unsigned int *)(v29 + 0x40) = sub_7f5c28(v35,0);
    *(unsigned int *)(v29 + 0x44) = sub_7f5c08(v35,0);
  }
  else {
    sub_11bd7bc();
    *(unsigned int *)(v29 + 0x38) = sub_7f5be4(0,0);
    sub_11bd7bc();
    *(unsigned int *)(v29 + 0x3c) = sub_7f5c18(0,0);
    sub_11bd7bc();
    *(unsigned int *)(v29 + 0x40) = sub_7f5c28(0,0);
    sub_11bd7bc();
    *(unsigned int *)(v29 + 0x44) = sub_7f5c08(0,0);
    sub_11bd7bc();
  }
  v88 = (int *)(v29 + 0x44);
  *(unsigned int *)(v29 + 0x48) = sub_7f5c38(v35,0);
  if (v38) // branch-flip
    *(unsigned int *)(v29 + 0x50) = sub_8b4160(v38,0);
  else {
    sub_11bd7bc();
    *(unsigned int *)(v29 + 0x50) = sub_8b4160(0,0);
    sub_11bd7bc();
  }
  *(unsigned int *)(v29 + 0x54) = sub_8b4150(v38,0);
  if (!v35)
    sub_11bd7bc();
  *(unsigned char *)(v29 + 0x4c) = sub_7f5bf4(v35,0) & 1;
  v83 = a0->field_0x20;
  if (!v83)
    sub_11bd7bc();
  *(unsigned char *)(v29 + 0x4d) = sub_7471d8(v83,0) & 1;
  v79 = **(long **)(*v17 + 0xa0);
  if (!v79)
    sub_11bd7bc();
  if (sub_89c9c4(v79,0)) { // branch-flip
    v79 = **(long **)(*v17 + 0xa0);
    if (!v79)
      sub_11bd7bc();
    v39 = sub_89c9c4(v79,0);
    if (!v39)
      sub_11bd7bc();
    v20 = sub_89f8c4(v39,0);
  }
  else {
    v20 = 0;
  }
  if (!v29)
    sub_11bd7bc();
  *(unsigned int *)(v29 + 0x5c) = v20;
  v79 = **(long **)(*v17 + 0xa0);
  if (!v79)
    sub_11bd7bc();
  if (sub_89c9c4(v79,0)) { // branch-flip
    v79 = **(long **)(*v17 + 0xa0);
    if (!v79)
      sub_11bd7bc();
    v40 = sub_89c9c4(v79,0);
    if (!v40)
      sub_11bd7bc();
    if (!(sub_8a13b4(v40,0) & 1)) goto label_7d9c50;
    v41 = *dat_185fd28;
    if ((*(unsigned char *)(v41 + 0x10a) & 1) && (!*(int *)(v41 + 0xbc)))
      sub_11a71d4(v41);
    v82 = sub_67341c(0,0) & 1;
  }
  else {
label_7d9c50:
    v82 = 0;
  }
  if (v29) // branch-flip
    *(unsigned char *)(v29 + 0x4e) = v82;
  else {
    sub_11bd7bc();
    dat_4e = v82;
    sub_11bd7bc();
  }
  *(char *)(v29 + 0x58) = 0;
  v42 = sub_854be4(0,0);
  if (!v42)
    sub_11bd7bc();
  v43 = (void *)sub_854c88(v42,0);
  if (v43) {
    v91 = (float)sub_612468(v43,0);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    sub_612434(v91 + (float)sub_7471f0(v83,0),v43,0);
    v44 = sub_60cf78(v43,0);
    if (!v44)
      sub_11bd7bc();
    v93 = *(float *)(v44 + 0x70);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    *(float *)(v44 + 0x70) = v93 + (float)sub_7471f0(v83,0);
    sub_612aa8(v43,sub_612ad4(v43,0) + 1,0);
    if ((!(sub_5e9fac(0,0) & 1)) && (sub_610c7c(v43,0))) {
      v79 = **(long **)(*v17 + 0xa0);
      if (!v79)
        sub_11bd7bc();
      if (!(sub_8a7420(v79,0) & 1)) goto label_7da1e8;
    }
    sub_92bc34(0,4,0);
    v45 = sub_11ca368(*dat_1883408);
    sub_1007b74(v45,*dat_189c9e8);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v46 = sub_7470ec(v83,0);
    if (!v46)
      sub_11bd7bc();
    v18 = sub_5d3c14(v46,0);
    v47 = sub_cd6090(&v18,0);
    if (!v45)
      sub_11bd7bc();
    v14 = dat_1879f00;
    sub_1009e0c(v45,0xdf,v47,*dat_1879f00);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v85 = *(long *)(v83 + 0x128);
    if (!v85)
      sub_11bd7bc();
    v21 = sub_10eb1b4(v85,*dat_18a80e0);
    v75 = *dat_1877020;
    if ((*(unsigned char *)(v75 + 0x10a) & 1) && (!*(int *)(v75 + 0xbc)))
      sub_11a71d4(v75);
    v19 = sub_ec05d4(0,v21,10,0);
    v48 = sub_d31d78(&v19,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe0,v48,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v49 = sub_748dbc(v83,0,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe1,v49,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v50 = sub_748dbc(v83,1,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe2,v50,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v51 = sub_748dbc(v83,2,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe3,v51,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v52 = sub_748dbc(v83,3,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe4,v52,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v53 = sub_748dbc(v83,4,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe5,v53,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v54 = sub_748dbc(v83,5,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe6,v54,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v55 = sub_748dbc(v83,6,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe7,v55,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v56 = sub_748dbc(v83,7,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe8,v56,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v57 = sub_748dbc(v83,8,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xe9,v57,*v14);
    v83 = a0->field_0x20;
    if (!v83)
      sub_11bd7bc();
    v58 = sub_748dbc(v83,9,0);
    if (!v45)
      sub_11bd7bc();
    sub_1009e0c(v45,0xea,v58,*v14);
    if (sub_5ebfc4(0,0) & 1) // branch-flip
      v74 = 0x33;
    else if (sub_5ec0a8(0,0) & 1) // branch-flip
      v74 = 0x34;
    else {
      v59 = sub_854be4(0,0);
      if (!v59)
        sub_11bd7bc();
      v60 = sub_854c88(v59,0);
      if (!v60)
        sub_11bd7bc();
      if (sub_610c7c(v60,0)) { // branch-flip
        v61 = sub_854be4(0,0);
        if (!v61)
          sub_11bd7bc();
        v62 = sub_854c88(v61,0);
        if (!v62)
          sub_11bd7bc();
        if ((int)sub_610c7c(v62,0) < 1) goto label_7da1e8;
        v74 = 0x36;
      }
      else {
        v74 = 0x35;
      }
    }
    sub_9222b4(0,v74,v45,0);
  }
label_7da1e8:
  if (a0->field_0x38) { // branch-flip
    v80 = **(long **)(*dat_18af978 + 0xa0);
    if (!v80)
      sub_11bd7bc();
    v63 = sub_848cb0(v80,0);
    if (!v63)
      sub_11bd7bc();
    v64 = sub_89da7c(v63,0);
    if (!v64)
      sub_11bd7bc();
    v65 = sub_ad7bec(v64,*v15);
    v66 = sub_11ca368(*dat_186cd60);
    sub_8b97ac(v66,0);
    if (!v29)
      sub_11bd7bc();
    v11 = *(unsigned char *)(v29 + 0x10);
    if (v66) { // branch-flip
      *(unsigned char *)(v66 + 0x10) = v11 ^ 1;
      *(unsigned int *)(v66 + 0x14) = a0->field_0x48;
      v94 = a0->field_0x4c;
    }
    else {
      sub_11bd7bc();
      dat_10 = v11 ^ 1;
      v5 = a0->field_0x48;
      sub_11bd7bc();
      dat_14 = v5;
      v94 = a0->field_0x4c;
      sub_11bd7bc();
    }
    *(unsigned int *)(v66 + 0x28) = v94;
    v86 = a0->field_0x28;
    if (!v86)
      sub_11bd7bc();
    *(unsigned int *)(v66 + 0x1c) = sub_7470a8(v86,0);
    v87 = a0->field_0x38;
    if (!v87)
      sub_11bd7bc();
    v67 = sub_6ff690(v87,0);
    if (!v67)
      sub_11bd7bc();
    if (!*(int *)(v67 + 0x18))
      sub_11bd6a0(sub_11be3a8(),0);
    v6 = *(unsigned int *)(v67 + 0x20);
    if (!v66)
      sub_11bd7bc();
    *(unsigned int *)(v66 + 0x2c) = v6;
    v87 = a0->field_0x38;
    if (!v87)
      sub_11bd7bc();
    v68 = sub_6ff690(v87,0);
    if (!v68)
      sub_11bd7bc();
    if (*(unsigned int *)(v68 + 0x18) <= 1)
      sub_11bd6a0(sub_11be3a8(),0);
    v7 = *(unsigned int *)(v68 + 0x24);
    if (!v66)
      sub_11bd7bc();
    *(unsigned int *)(v66 + 0x30) = v7;
    if (!v65)
      sub_11bd7bc();
    *(unsigned int *)(v66 + 0x50) = sub_8b4160(v65,0);
    v86 = a0->field_0x28;
    if (!v86)
      sub_11bd7bc();
    *(unsigned char *)(v66 + 0x4d) = sub_7471d8(v86,0) & 1;
    *(char *)(v66 + 0x58) = a0->field_0x52;
    if (!v65)
      sub_11bd7bc();
    *(unsigned int *)(v66 + 0x54) = sub_8b4150(v65,0);
    v79 = **(long **)(*v17 + 0xa0);
    if (!v79)
      sub_11bd7bc();
    if (sub_8a6528(v79,0) & 1) {
      if (!v29)
        sub_11bd7bc();
      v8 = *(unsigned int *)(v29 + 0x50);
      if (!v66)
        sub_11bd7bc();
      *(unsigned int *)(v66 + 0x50) = v8;
      if (!v29)
        sub_11bd7bc();
      *(unsigned int *)(v66 + 0x54) = *(unsigned int *)(v29 + 0x54);
    }
    v79 = **(long **)(*v17 + 0xa0);
    if (!v79)
      sub_11bd7bc();
    if (sub_89c9c4(v79,0)) { // branch-flip
      v79 = **(long **)(*v17 + 0xa0);
      if (!v79)
        sub_11bd7bc();
      v69 = sub_89c9c4(v79,0);
      if (!v69)
        sub_11bd7bc();
      v22 = sub_89f8c4(v69,0);
    }
    else {
      v22 = 0;
    }
    if (!v66)
      sub_11bd7bc();
    *(unsigned int *)(v66 + 0x5c) = v22;
  }
  else {
    v66 = 0;
  }
  v70 = *dat_186a7a0;
  if ((*(unsigned char *)(v70 + 0x10a) & 1) && (!*(int *)(v70 + 0xbc)))
    sub_11a71d4(v70);
  sub_8b9e40(0,v29,0);
  sub_8b98d4(0,v66,0);
  if (!v29)
    sub_11bd7bc();
  if (*(unsigned char *)(v29 + 0x10)) { // branch-flip
    sub_6bcf40(0x3f800000,0,2,0);
    sub_62b290(0x3f800000,0,0,0);
    v92 = *(unsigned int *)(v29 + 0x14);
  }
  else {
    v92 = *(unsigned int *)(v29 + 0x14);
  }
  sub_6bcf40(((union { unsigned int from; float to; }){ .from = v92 }).to,0,1,0);
  sub_6bcf40(0x3f800000,0,8,0);
  sub_62b290(0x3f800000,0,6,0);
  sub_6bcf40((float)*v88,0,7,0);
  sub_62b290((float)*v88,0,2,0);
  sub_6bcf40((float)*v88,0,5,0);
  sub_62b290((float)*v88,0,3,0);
  v79 = **(long **)(*v17 + 0xa0);
  if (!v79)
    sub_11bd7bc();
  v71 = sub_89c9c4(v79,0);
  if (!v71)
    sub_11bd7bc();
  v12 = (!*(char *)(v71 + 0x5c)) ? 0x3e800000 : 0x3f000000;
  sub_6bcf40(((union { unsigned int from; float to; }){ .from = v12 }).to,0,4,0);
  v79 = **(long **)(*v17 + 0xa0);
  if (!v79)
    sub_11bd7bc();
  v72 = sub_89c9c4(v79,0);
  if (!v72)
    sub_11bd7bc();
  v13 = (!*(char *)(v72 + 0x5c)) ? 0x3e800000 : 0x3f000000;
  sub_62b290(v13,0,4,0);
  v16 = dat_187ff20;
  v73 = *dat_187ff20;
  if ((*(unsigned char *)(v73 + 0x10a) & 1) && (!*(int *)(v73 + 0xbc))) {
    sub_11a71d4(v73);
    v73 = *v16;
  }
  if ((*(int *)(*(long *)(v73 + 0xa0) + 4) == 3) && (sub_6bc4f8(0,0)))
    sub_6bcbd0(0,1,0);
  if (!v29)
    sub_11bd7bc();
  if (*(char *)(v29 + 0x4c)) {
    sub_6bcf40(0x3f800000,0,6,0);
    sub_62b290(0x3f800000,0,1,0);
    sub_6bcf40((float)*v88 + 1.0f,0,5,0);
    sub_62b290(0x3f800000,0,3,0);
  }
  if (!v66)
    return;
  v95 = *(float *)(v66 + 0x14) - *(float *)(v29 + 0x14);
  if (!(0.0f < v95))
    return;
  sub_6bcf40(v95,0,3,0);
  sub_62b290(v95,0,8,0);
}
