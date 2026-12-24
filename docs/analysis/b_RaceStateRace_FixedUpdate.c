void sub_7d8fd0(struct_0 *a0)
{
  unsigned int *v1; // x8 | x9
  unsigned int *v2; // x8 | x9
  unsigned int *v3; // x8 | x9
  unsigned int *v4; // x8 | x9
  unsigned int *v5; // x8 | x9
  char v6; // w20
  long *v7; // ram 0x1895aa0 | x22
  long *v8; // ram 0x1895f80 | x21 | x22
  long *v9; // ram 0x18ae2d8 | x20
  bool v10; // tmpzr | w20 | zr
  long v11; // x0 | x20
  long v12; // x0
  long v13; // x0 | x20
  long v14; // x0
  unsigned long v15; // x0
  long v16; // x0 | x20
  long v17; // x0 | x21
  unsigned long v18; // x1
  unsigned long v19; // x3
  char v20; // w8
  unsigned int v21; // w8
  void *v22; // x20 | x8
  void *v23; // x19
  long v24; // x20
  long v25; // x20
  long v26; // x20
  long v27; // x20
  long v28; // x20
  long v29; // x20 | x21
  long v30; // x20
  long v31; // x20
  unsigned long v32; // x20
  long v33; // x0 | x20 | x21
  long v34; // x0 | x21
  long v35; // x21
  float v36; // s0 | s8
  float v37; // s0
  float v38; // s0
  unsigned long v39; // d0 | d8
  float v40; // s9
  float v41; // s10
  unsigned __int128 v42; // x1:x0
  
  if (!(dat_195f25c & 1)) {
    sub_11951ec(*dat_188ddc0);
    dat_195f25c = 1;
  }
  if (!a0->field_0x60) {
    v24 = a0->field_0x18;
    a0->field_0x60 = 1;
    if (!v24)
      sub_11bd7bc();
    v25 = *(long *)(v24 + 0x10);
    if (!v25)
      sub_11bd7bc();
    v11 = sub_89dbac(v25,0);
    if (!v11)
      sub_11bd7bc();
    sub_89e6e8(v11,*dat_185f680,0);
  }
  v26 = **(long **)(*dat_18af978 + 0xa0);
  if (!v26)
    sub_11bd7bc();
  sub_849648(v26,0);
  v7 = dat_1895aa0;
  v22 = (void *)**(unsigned long **)(*dat_1895aa0 + 0xa0);
  if (*(char *)&a0->field_0x50) // branch-flip
    v39 = a0->field_0x44;
  else {
    v33 = a0->field_0x30;
    if (!v33)
      sub_11bd7bc();
    v39 = sub_6ff698(v33,0);
  }
  if (!v22)
    sub_11bd7bc();
  sub_8b2444(v39,v22,0);
  v27 = a0->field_0x20;
  if (!v27)
    sub_11bd7bc();
  v36 = (float)sub_7471f0(v27,0);
  v9 = dat_18ae2d8;
  v40 = a0->field_0x40;
  v20 = *(char *)&a0->field_0x50;
  if ((!v20) && (v40 < v36)) {
    v12 = *dat_18ae2d8;
    if ((*(unsigned char *)(v12 + 0x10a) & 1) && (!*(int *)(v12 + 0xbc))) {
      sub_11a71d4(v12);
      v12 = *v9;
    }
    if (**(char **)(v12 + 0xa0)) {
      if ((*(unsigned char *)(v12 + 0x10a) & 1) && (!*(int *)(v12 + 0xbc)))
        sub_11a71d4(v12);
      sub_787cb0(0,0); // tail-call
      return;
    }
    *(char *)&a0->field_0x50 = 1;
    v8 = dat_1895f80;
    v28 = **(long **)(*dat_1895f80 + 0xa0);
    if (!v28)
      sub_11bd7bc();
    if (sub_89c9c4(v28,0)) { // branch-flip
      v29 = **(long **)(*v8 + 0xa0);
      if (!v29)
        sub_11bd7bc();
      v13 = sub_89c9c4(v29,0);
      if (!v13)
        sub_11bd7bc();
      v6 = *(char *)(v13 + 0x5c);
      v33 = a0->field_0x30;
      if (!v33)
        sub_11bd7bc();
      v1 = (unsigned int *)(v33 + 0x2c);
      if (v6)
        v1 = (unsigned int *)(v33 + 0x30);
      v21 = *v1;
    }
    else {
      v33 = a0->field_0x30;
      if (!v33)
        sub_11bd7bc();
      v21 = *(unsigned int *)(v33 + 0x2c);
    }
    a0->field_0x44 = v21;
    v30 = **(long **)(*v7 + 0xa0);
    if (!v30)
      sub_11bd7bc();
    v31 = *(long *)(v30 + 0x88);
    if (!v31)
      sub_11bd7bc();
    sub_89e864(v31,0);
    v20 = *(char *)&a0->field_0x50;
  }
  if (v20) {
    v32 = a0->field_0x28;
    v14 = *dat_1899ba0;
    if ((*(unsigned char *)(v14 + 0x10a) & 1) && (!*(int *)(v14 + 0xbc)))
      sub_11a71d4(v14);
    v15 = sub_111e820(0,v32,0,0);
    v8 = dat_1895f80;
    if (v15 & 1) {
      v28 = **(long **)(*dat_1895f80 + 0xa0);
      if (!v28)
        sub_11bd7bc();
      if (sub_89c9c4(v28,0)) { // branch-flip
        v29 = **(long **)(*v8 + 0xa0);
        if (!v29)
          sub_11bd7bc();
        v16 = sub_89c9c4(v29,0);
        if (!v16)
          sub_11bd7bc();
        v10 = *(char *)(v16 + 0x5c) != '\0';
      }
      else {
        v10 = 0;
      }
      v41 = a0->field_0x54;
      v37 = (float)sub_112906c(0,0);
      v34 = a0->field_0x28;
      v41 = v41 + v37;
      a0->field_0x54 = v41;
      if (!v34)
        sub_11bd7bc();
      v38 = (float)sub_7471f0(v34,0);
      if (!(dat_129d048 < v41)) {
        if (a0->field_0x40 < v38) {
          v35 = a0->field_0x38;
          ((char *)&a0->field_0x50)[1] = 1;
          if (!v35)
            sub_11bd7bc();
          v2 = (unsigned int *)(v35 + 0x30);
          if (!v10)
            v2 = (unsigned int *)(v35 + 0x2c);
          v35 = a0->field_0x38;
          a0->field_0x48 = *v2;
          if (!v35)
            sub_11bd7bc();
          v3 = (unsigned int *)(v35 + 0x44);
          if (!v10)
            v3 = (unsigned int *)(v35 + 0x40);
          a0->field_0x4c = *v3;
        }
        goto label_7d9480;
      }
      if (v38 < a0->field_0x40) {
        v29 = **(long **)(*v8 + 0xa0);
        if (!v29)
          sub_11bd7bc();
        v18 = 0;
        if (sub_89c9c4(v29,0)) { // branch-flip
          v29 = **(long **)(*v8 + 0xa0);
          if (!v29)
            sub_11bd7bc();
          v17 = sub_89c9c4(v29,0);
          if (!v17)
            sub_11bd7bc();
          v42 = sub_89fc88(v17,0);
          v18 = SUB168(v42,8);
          v19 = SUB168(v42,0) & 0xffffffff;
        }
        else {
          v19 = 0;
        }
        a0->field_0x48 = sub_7d94e8(a0,v18,v10,v19);
        a0->field_0x52 = 1;
      }
      else {
        v35 = a0->field_0x38;
        if (!v35)
          sub_11bd7bc();
        v4 = (unsigned int *)(v35 + 0x30);
        if (!v10)
          v4 = (unsigned int *)(v35 + 0x2c);
        v35 = a0->field_0x38;
        a0->field_0x48 = *v4;
        if (!v35)
          sub_11bd7bc();
        v5 = (unsigned int *)(v35 + 0x44);
        if (!v10)
          v5 = (unsigned int *)(v35 + 0x40);
        a0->field_0x4c = *v5;
      }
    }
    ((char *)&a0->field_0x50)[1] = 1;
  }
label_7d9480:
  if (((v40 < v36) && (a0->field_0x50 & 0xff)) && (0x100 <= a0->field_0x50)) {
    sub_7d95ec(a0);
    v23 = (void *)a0->field_0x18;
    if (!v23)
      sub_11bd7bc();
    sub_7d5b94(v23,6); // tail-call
    return;
  }
}
