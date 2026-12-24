void sub_7d60f8(struct_1 *a0) // return-dupe x4, ternary x3
{
  unsigned int v1; // w21
  long *v2; // ram 0x185fc38 | x20
  long *v3; // ram 0x186a7a0 | x22
  long *v4; // ram 0x1895f80 | x23
  long *v5; // ram 0x18ac1f0 | x20
  long *v6; // ram 0x18b2650 | x23
  float v7; // s1 | stack - 0x54
  bool v8; // tmpzr | w20 | zr
  int v9; // w0 | w20
  long v10; // x0 | x20
  long v11; // x0 | x8
  long v12; // x0 | x20
  long v13; // x0 | x20
  long v14; // x0 | x21
  long v15; // x0 | x20
  long v16; // x0 | x8
  long v17; // x0 | x21
  long v18; // x0 | x21
  long v19; // x0
  long v20; // x0 | x21
  long v21; // x0 | x21
  long v22; // x0
  long v23; // x0 | x20
  long v24; // x0 | x20
  long v25; // x0 | x21
  long v26; // x0 | x21
  long v27; // x0 | x20
  long v28; // x0 | x20
  long v29; // x0
  unsigned long v30; // x0 | x22
  long v31; // x0
  long v32; // x0
  unsigned long v33; // x0 | x20
  unsigned long v34; // x0 | x21
  long v35; // x0 | x22
  long v36; // x0 | x20
  unsigned long v37; // x1
  unsigned long v38; // x2
  unsigned long v39; // x2
  unsigned long *v40; // ram 0x1875990 | ram 0x18919f8 | x8
  long v41; // x8
  unsigned long *v42; // ram 0x185e308 | ram 0x185e838 | ram 0x1863a30 | ram 0x1888ca0 | x10 | x8 | x9
  long v43; // x20
  long v44; // x20 | x21
  long v45; // x20
  unsigned long v46; // x20
  long v47; // x20
  long v48; // x21
  long v49; // x21
  long v50; // x21
  long v51; // x21
  unsigned long v52; // x21
  unsigned long v53; // x22
  unsigned long v54; // x22
  float v55; // s0 | s8
  float v56; // s0 | s8
  
  if (!(dat_195f24a & 1)) {
    sub_11951ec(*dat_1880d78);
    dat_195f24a = 1;
  }
  v7 = 0.0f;
  v56 = a0->field_0x28;
  a0->field_0x28 = v56 + (float)sub_112906c(0,0);
  v43 = **(long **)(*dat_18af978 + 0xa0);
  if (!v43)
    sub_11bd7bc();
  sub_849758(v43,0);
  v56 = a0->field_0x28;
  if (v56 < dat_129d04c)
    return;
  if (a0->field_0x2d) goto label_7d668c;
  v10 = sub_5fde40(0,0);
  if (!v10)
    sub_11bd7bc();
  sub_5fe190(0x3f000000,0.0f,v10,0);
  v3 = dat_186a7a0;
  v11 = *dat_186a7a0;
  if ((*(unsigned char *)(v11 + 0x10a) & 1) && (!*(int *)(v11 + 0xbc)))
    sub_11a71d4(v11);
  v12 = sub_8b5b74(0,0);
  if (!v12)
    sub_11bd7bc();
  v40 = (*(char *)(v12 + 0x10)) ? dat_1875990 : dat_18919f8; // branch-flip
  sub_7a8a68(0,*v40,0,0);
  v4 = dat_1895f80;
  v44 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v44)
    sub_11bd7bc();
  v13 = sub_89c9c4(v44,0);
  v41 = *dat_1874568;
  if ((*(unsigned char *)(v41 + 0x10a) & 1) && (!*(int *)(v41 + 0xbc)))
    sub_11a71d4(v41);
  if (!v13)
    sub_11bd7bc();
  if (*(char *)(v13 + 0x5d)) { // branch-flip
    v14 = sub_89fc00(v13,0);
    if (!v14)
      sub_11bd7bc();
    v37 = *(unsigned long *)(v14 + 0x10);
    v38 = *dat_18b0320;
    if (v13 == sub_ae9568(0,v37,v38)) goto label_7d6438;
    if (!v13)
      sub_11bd7bc();
    if (*(char *)(v13 + 0x5c)) { // branch-flip
      v45 = **(long **)(*v4 + 0xa0);
      if (!v45)
        sub_11bd7bc();
      v15 = sub_89c9c4(v45,0);
      if (!v15)
        sub_11bd7bc();
      v6 = dat_18b2650;
      v46 = *(unsigned long *)(v15 + 0x60);
      v16 = *dat_18b2650;
      if ((*(unsigned char *)(v16 + 0x10a) & 1) && (!*(int *)(v16 + 0xbc)))
        sub_11a71d4(v16);
      v17 = sub_7e9e94(0,0);
      if (!v17)
        sub_11bd7bc();
      v18 = sub_7ead68(v17,0);
      if (!v18)
        sub_11bd7bc();
      v48 = *(long *)(v18 + 0x38);
      if (!v48)
        sub_11bd7bc();
      v39 = *dat_1881570;
      if (sub_f5af6c(v48,v46,v39) & 1) { // branch-flip
        v19 = *v6;
        v7 = 0.0f;
        if ((*(unsigned char *)(v19 + 0x10a) & 1) && (!*(int *)(v19 + 0xbc)))
          sub_11a71d4(v19);
        v20 = sub_7e9e94(0,0);
        if (!v20)
          sub_11bd7bc();
        v21 = sub_7ead68(v20,0);
        if (!v21)
          sub_11bd7bc();
        v49 = *(long *)(v21 + 0x38);
        if (!v49)
          sub_11bd7bc();
        sub_f5bc00(v49,v46,&v7,*dat_187c560);
        v22 = *v3;
        if ((*(unsigned char *)(v22 + 0x10a) & 1) && (!*(int *)(v22 + 0xbc)))
          sub_11a71d4(v22);
        v23 = sub_8b5b74(0,0);
        if (!v23)
          sub_11bd7bc();
        v8 = *(float *)(v23 + 0x14) <= v7;
      }
      else {
        v22 = *v3;
        if ((*(unsigned char *)(v22 + 0x10a) & 1) && (!*(int *)(v22 + 0xbc)))
          sub_11a71d4(v22);
        v28 = sub_8b5b74(0,0);
        if (!v28)
          sub_11bd7bc();
        v8 = *(char *)(v28 + 0x10) != '\0';
      }
    }
    else {
      if (!sub_8a35a8(0,0))
        sub_11bd7bc();
      v9 = sub_8a3974();
      v16 = *dat_18b2650;
      if ((*(unsigned char *)(v16 + 0x10a) & 1) && (!*(int *)(v16 + 0xbc)))
        sub_11a71d4(v16);
      v25 = sub_7e9e94(0,0);
      if (!v25)
        sub_11bd7bc();
      v26 = sub_7e9e24(v25,0);
      if (!v26)
        sub_11bd7bc();
      v55 = (float)sub_746dac(0,v9 - sub_874db8(v26,0),0);
      v22 = *v3;
      if ((*(unsigned char *)(v22 + 0x10a) & 1) && (!*(int *)(v22 + 0xbc)))
        sub_11a71d4(v22);
      v27 = sub_8b5b74(0,0);
      if (!v27)
        sub_11bd7bc();
      v8 = 0.0f < v55 - *(float *)(v27 + 0x14);
    }
    v42 = (!v8) ? dat_185e308 : dat_1888ca0;
  }
  else {
label_7d6438:
    v22 = *v3;
    if ((*(unsigned char *)(v22 + 0x10a) & 1) && (!*(int *)(v22 + 0xbc)))
      sub_11a71d4(v22);
    v24 = sub_8b5b74(0,0);
    if (!v24)
      sub_11bd7bc();
    v8 = *(char *)(v24 + 0x10) != '\0';
    v42 = (!v8) ? dat_1863a30 : dat_185e838;
  }
  v53 = *v42;
  v50 = **(long **)(*dat_1895aa0 + 0xa0);
  if (!v50)
    sub_11bd7bc();
  v51 = *(long *)(v50 + 0x78);
  v29 = *dat_186dec0;
  if ((*(unsigned char *)(v29 + 0x10a) & 1) && (!*(int *)(v29 + 0xbc)))
    sub_11a71d4(v29);
  v30 = sub_753780(0,v53,0);
  if (!v51)
    sub_11bd7bc();
  sub_89cf70(v51,v30,v8,0);
  v5 = dat_18ac1f0;
  v31 = *dat_18ac1f0;
  if ((*(unsigned char *)(v31 + 0x10a) & 1) && (!*(int *)(v31 + 0xbc))) {
    sub_11a71d4(v31);
    v31 = *v5;
  }
  v1 = a0->field_0x30;
  v47 = **(long **)(v31 + 0xa0);
  if (!v47)
    sub_11bd7bc();
  sub_922328(v47,v1,0);
  v56 = a0->field_0x28;
  a0->field_0x2d = 1;
label_7d668c:
  v2 = dat_185fc38;
  if (v56 < 2.0f)
    return;
  if (!a0->field_0x2e) {
    v32 = *dat_185fc38;
    if ((*(unsigned char *)(v32 + 0x10a) & 1) && (!*(int *)(v32 + 0xbc))) {
      sub_11a71d4(v32);
      v32 = *v2;
    }
    v54 = **(unsigned long **)(v32 + 0xa0);
    v52 = *dat_1880c10;
    v33 = sub_11ca368(*dat_1874eb8);
    sub_8561a0(v33,v54,v52,0);
    v44 = **(long **)(*dat_1895f80 + 0xa0);
    if (!v44)
      sub_11bd7bc();
    v34 = sub_89c9c4(v44,0);
    v11 = *dat_186a7a0;
    if ((*(unsigned char *)(v11 + 0x10a) & 1) && (!*(int *)(v11 + 0xbc)))
      sub_11a71d4(v11);
    v35 = sub_8b5b74(0,0);
    if (!v35)
      sub_11bd7bc();
    sub_843554(0,v33,v34,(unsigned char)*(char *)(v35 + 0x10),0);
    a0->field_0x2e = 1;
  }
  if (a0->field_0x2c) {
    v36 = sub_855148(0,0);
    if (!v36)
      sub_11bd7bc();
    if (!*(char *)(v36 + 0xd8)) {
      sub_7d67d0(a0);
      return;
    }
    return;
  }
}
