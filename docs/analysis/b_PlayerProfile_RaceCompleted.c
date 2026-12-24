void sub_6168ec(struct_1 *a0,struct_0 *a1,unsigned long a2) // return-dupe
{
  unsigned int v1; // w26
  int v2; // w21
  int v3; // w21
  int v4; // w21
  int v5; // w21
  char v6; // w24
  char v7; // w21
  long *v8; // ram 0x1861020 | x23
  long *v9; // ram 0x1895f80 | x25
  unsigned int v10; // w0 | w24
  void *v11; // x0 | x20
  long v12; // x0 | x21 | x23
  long v13; // x0 | x24
  long v14; // x0 | x24
  unsigned long v15; // x0
  long v16; // x0
  long v17; // x0 | x23
  long v18; // x0 | x23
  long v19; // x8
  long v20; // x20
  int *v21; // x20
  int *v22; // x20
  int *v23; // x20
  long v24; // x20
  int *v25; // x20
  int v26; // ram 0x170 | w21
  int v27; // ram 0x154 | w21
  int v28; // ram 0x174 | w21
  int v29; // ram 0x10 | w21
  int *v30; // x21
  int v31; // ram 0x78 | w22
  int *v32; // x22
  int v33; // ram 0x148 | w23
  long v34; // x20 | x23 | x8
  int *v35; // x23
  int *v36; // x23
  int *v37; // x23
  int *v38; // x23
  int v39; // ram 0x204 | w24
  int v40; // ram 0x144 | w24
  int v41; // ram 0x13c | w24
  int v42; // ram 0x74 | w24
  long v43; // x22 | x23 | x24
  float v44; // s8
  
  if (!(dat_195e26c & 1)) {
    sub_11951ec(*dat_1867868);
    dat_195e26c = 1;
  }
  v9 = dat_1895f80;
  v20 = **(long **)(*dat_1895f80 + 0xa0);
  if (!v20)
    sub_11bd7bc();
  v11 = (void *)sub_89c9c4(v20,0);
  if (!v11)
    sub_11bd7bc();
  if (!((long *)v11)[3])
    return;
  v12 = sub_60cf78(a0);
  if (!(sub_5e9fac(0,0) & 1)) {
    v43 = **(long **)(*v9 + 0xa0);
    if (!v43)
      sub_11bd7bc();
    if (!(sub_8a6528(v43,0) & 1)) {
      if (!v11)
        sub_11bd7bc();
      if (!(sub_8a13b4(v11,0) & 1)) {
        v13 = sub_60cf78(a0);
        if (!v13)
          sub_11bd7bc();
        v44 = *(float *)(v13 + 0x84);
        if (!a1)
          sub_11bd7bc();
        if (v44 < *(float *)a1->field_0x1c) {
          v14 = sub_60cf78(a0);
          v1 = *(unsigned int *)a1->field_0x1c;
          if (!v14)
            sub_11bd7bc();
          *(unsigned int *)(v14 + 0x84) = v1;
        }
        if (!a1)
          sub_11bd7bc();
        sub_616698(a1->field_0x14,a0,v11);
      }
    }
  }
  if (!v11)
    sub_11bd7bc();
  if (((char *)v11)[0x5d]) {
    v10 = sub_8a1954(v11,0);
    v19 = *dat_18a64c0;
    if ((*(unsigned char *)(v19 + 0x10a) & 1) && (!*(int *)(v19 + 0xbc)))
      sub_11a71d4(v19);
    sub_87554c(0,v10,a1,a2,0);
  }
  v43 = **(long **)(*v9 + 0xa0);
  if (!v43)
    sub_11bd7bc();
  if (sub_8a6528(v43,0) & 1) {
    v34 = a0->field_0x18;
    if (!a1)
      sub_11bd7bc();
    v6 = a1->field_0x10;
    if (!v34)
      sub_11bd7bc();
    *(char *)(v34 + 300) = v6;
    a0->field_0x14 = a0->field_0x14 + 1;
  }
  v34 = a0->field_0x18;
  if (!v34)
    sub_11bd7bc();
  if (1 <= *(int *)(v34 + 0x204)) {
    v43 = **(long **)(*v9 + 0xa0);
    if (!v43)
      sub_11bd7bc();
    v15 = sub_8a71ec(v43,0);
    v8 = dat_1861020;
    if (v15 & 1) {
      v16 = *dat_1861020;
      if ((*(unsigned char *)(v16 + 0x10a) & 1) && (!*(int *)(v16 + 0xbc))) {
        sub_11a71d4(v16);
        v16 = *v8;
      }
      *(char *)(*(long *)(v16 + 0xa0) + 8) = 1;
      v34 = a0->field_0x18;
      if (v34) { // branch-flip
        v39 = *(int *)(v34 + 0x204);
        v35 = (int *)(v34 + 0x204);
      }
      else {
        sub_11bd7bc();
        v39 = dat_204;
        v35 = (int *)0x204;
        sub_11bd7bc();
      }
      *v35 = v39 + -1;
      v34 = a0->field_0x18;
      if (v34) { // branch-flip
        v40 = *(int *)(v34 + 0x144);
        v36 = (int *)(v34 + 0x144);
      }
      else {
        sub_11bd7bc();
        v40 = dat_144;
        v36 = (int *)0x144;
        sub_11bd7bc();
      }
      *v36 = v40 + 1;
      goto label_616bd4;
    }
  }
  v8 = dat_1861020;
  v16 = *dat_1861020;
  if ((*(unsigned char *)(v16 + 0x10a) & 1) && (!*(int *)(v16 + 0xbc))) {
    sub_11a71d4(v16);
    v16 = *v8;
  }
  *(char *)(*(long *)(v16 + 0xa0) + 8) = 0;
label_616bd4:
  v43 = **(long **)(*v9 + 0xa0);
  if (!v43)
    sub_11bd7bc();
  v17 = sub_89c9c4(v43,0);
  if (!v17)
    sub_11bd7bc();
  if (sub_8a1460(v17,0) & 1) { // branch-flip
    sub_616f34(a0,1);
    sub_617390(a0);
    if (!a1)
      sub_11bd7bc();
    v7 = a1->field_0x10;
    v34 = a0->field_0x18;
    if (!v34)
      sub_11bd7bc();
    if (v7) { // branch-flip
      v2 = *(int *)(v34 + 0x14c);
      if (!v34)
        sub_11bd7bc();
      *(int *)(v34 + 0x14c) = v2 + 1;
      v34 = a0->field_0x18;
      if (v34) { // branch-flip
        v26 = *(int *)(v34 + 0x170);
        v21 = (int *)(v34 + 0x170);
      }
      else {
        sub_11bd7bc();
        v26 = dat_170;
        v21 = (int *)0x170;
        sub_11bd7bc();
      }
      *v21 = v26 + 1;
      v34 = a0->field_0x18;
      if (v34) { // branch-flip
        v27 = *(int *)(v34 + 0x154);
        v22 = (int *)(v34 + 0x154);
      }
      else {
        sub_11bd7bc();
        v27 = dat_154;
        v22 = (int *)0x154;
        sub_11bd7bc();
      }
      *v22 = v27 + 1;
    }
    else {
      v4 = *(int *)(v34 + 0x158);
      if (!v34)
        sub_11bd7bc();
      *(int *)(v34 + 0x158) = v4 + 1;
      v34 = a0->field_0x18;
      if (v34) { // branch-flip
        v28 = *(int *)(v34 + 0x174);
        v23 = (int *)(v34 + 0x174);
      }
      else {
        sub_11bd7bc();
        v28 = dat_174;
        v23 = (int *)0x174;
        sub_11bd7bc();
      }
      *v23 = v28 + 1;
      v34 = a0->field_0x18;
      if (!v34)
        sub_11bd7bc();
      *(unsigned int *)(v34 + 0x154) = 0;
    }
  }
  else {
    v43 = **(long **)(*v9 + 0xa0);
    if (!v43)
      sub_11bd7bc();
    v18 = sub_89c9c4(v43,0);
    if (!v18)
      sub_11bd7bc();
    if (sub_8a1698(v18,0) & 1) { // branch-flip
      if (!a1)
        sub_11bd7bc();
      v7 = a1->field_0x10;
      v34 = a0->field_0x18;
      if (!v34)
        sub_11bd7bc();
      if (v7) { // branch-flip
        v3 = *(int *)(v34 + 0x178);
        if (!v34)
          sub_11bd7bc();
        *(int *)(v34 + 0x178) = v3 + 1;
      }
      else {
        v5 = *(int *)(v34 + 0x17c);
        if (!v34)
          sub_11bd7bc();
        *(int *)(v34 + 0x17c) = v5 + 1;
      }
    }
    else {
      if (!(sub_5e9fac(0,0) & 1)) {
        v34 = a0->field_0x18;
        if (v34) { // branch-flip
          v41 = *(int *)(v34 + 0x13c);
          v37 = (int *)(v34 + 0x13c);
        }
        else {
          sub_11bd7bc();
          v41 = dat_13c;
          v37 = (int *)0x13c;
          sub_11bd7bc();
        }
        *v37 = v41 + 1;
        v43 = **(long **)(*v9 + 0xa0);
        if (!v43)
          sub_11bd7bc();
        if (!(sub_8a6528(v43,0) & 1)) {
          if (v12) { // branch-flip
            v38 = (int *)(v12 + 0x74);
            v42 = *v38;
          }
          else {
            sub_11bd7bc();
            v42 = dat_74;
            v38 = (int *)0x74;
            sub_11bd7bc();
          }
          *v38 = v42 + 1;
        }
      }
      if (!a1)
        sub_11bd7bc();
      if (a1->field_0x10) {
        if (!(sub_5e9fac(0,0) & 1)) {
          v34 = a0->field_0x18;
          if (v34) { // branch-flip
            v33 = *(int *)(v34 + 0x148);
            v32 = (int *)(v34 + 0x148);
          }
          else {
            sub_11bd7bc();
            v33 = dat_148;
            v32 = (int *)0x148;
            sub_11bd7bc();
          }
          *v32 = v33 + 1;
          v43 = **(long **)(*v9 + 0xa0);
          if (!v43)
            sub_11bd7bc();
          if (!(sub_8a6528(v43,0) & 1)) {
            if (v12) { // branch-flip
              v30 = (int *)(v12 + 0x78);
              v31 = *v30;
            }
            else {
              sub_11bd7bc();
              v31 = dat_78;
              v30 = (int *)0x78;
              sub_11bd7bc();
            }
            *v30 = v31 + 1;
          }
        }
        if (!v11)
          sub_11bd7bc();
        sub_6174a4(a0,sub_89f8c4(v11,0));
      }
    }
  }
  v34 = a0->field_0x18;
  if (!v34)
    sub_11bd7bc();
  v24 = *(long *)(v34 + 0x30);
  if (v24) { // branch-flip
    v25 = (int *)(v24 + 0x10);
    v29 = *v25;
  }
  else {
    sub_11bd7bc();
    v29 = dat_10;
    v25 = (int *)0x10;
    sub_11bd7bc();
  }
  *v25 = v29 + 1;
  a0->field_0x10 = a0->field_0x10 + 1;
}
