float sub_749108(unsigned long a0,struct_0 *a1,unsigned int a2,float *a3)
{
  float v1; // ram 0x129d03c | s9
  long *v2; // ram 0x1877020 | x22
  long v3; // x0
  long v4; // x0
  long v5; // x0 | x19 | x21 | x8
  long v6; // x21
  long v7; // ram 0x10 | x23
  float v8; // s0
  float v9; // s0 | s8
  float v10; // s0 | s9
  float v11; // s0
  float v12; // ram 0xc8 | s10 | s8
  float v13; // s9
  float v14; // s9
  float v15; // s9
  float v16; // ram 0xc8 | s10 | s8
  float v17; // ram 0x129d4e4 | ram 0x129d958 | s0 | s1 | s11
  float v18; // ram 0xb8 | s12
  
  if (!(dat_195ed5a & 1)) {
    sub_11951ec(*dat_18ab718);
    dat_195ed5a = 1;
  }
  v17 = dat_129d958;
  if (!(a2 & 1))
    v17 = dat_129d4e4;
  if (a1) { // branch-flip
    v12 = a1->field_0xc8;
    v18 = a1->field_0xb8;
    v16 = v12;
  }
  else {
    sub_11bd7bc();
    v16 = dat_c8;
    sub_11bd7bc();
    v18 = dat_b8;
    sub_11bd7bc();
    v12 = dat_c8;
    sub_11bd7bc();
  }
  v13 = a1->field_0xcc;
  v8 = (float)sub_112906c(0,0);
  v2 = dat_1877020;
  v3 = *dat_1877020;
  if ((*(unsigned char *)(v3 + 0x10a) & 1) && (!*(int *)(v3 + 0xbc)))
    sub_11a71d4(v3);
  v1 = dat_129d03c;
  v9 = (float)sub_ec07b8((v12 - v13) / v8,dat_129d038,dat_129d03c,0,0);
  v5 = a1->field_0xf0;
  if (!v5)
    sub_11bd7bc();
  v6 = *(long *)(v5 + 0x10);
  if (!v6)
    sub_11bd7bc();
  if (*(unsigned int *)(v6 + 0x18) <= 1)
    sub_11bd6a0(sub_11be3a8(),0);
  if (*(float *)(v6 + 0x24) == -1.0f) {
    if (!a1)
      sub_11bd7bc();
    v5 = a1->field_0xf0;
    if (v5) // branch-flip
      v7 = *(long *)(v5 + 0x10);
    else {
      sub_11bd7bc();
      v7 = dat_10;
      v5 = a1->field_0xf0;
      if (!v5) {
        sub_11bd7bc();
        v5 = 0;
      }
    }
    v10 = (float)sub_6ff698(v5,0);
    if (!v7)
      sub_11bd7bc();
    if (*(unsigned int *)(v7 + 0x18) <= 1)
      sub_11bd6a0(sub_11be3a8(),0);
    *(float *)(v7 + 0x24) = (v1 - v16) / v9 + v10;
  }
  v4 = *v2;
  v14 = v16 * v16 + (v17 - v18) * (v9 + v9);
  if ((*(unsigned char *)(v4 + 0x10a) & 1) && (!*(int *)(v4 + 0xbc)))
    sub_11a71d4(v4);
  v11 = SQRT(v14);
  if (NAN(v11))
    v11 = sqrtf(v14);
  v15 = (v11 - v16) / v9;
  *a3 = (v16 + v9 * v15) * dat_129e434;
  if (!a1)
    sub_11bd7bc();
  v5 = a1->field_0xf0;
  if (!v5)
    sub_11bd7bc();
  return v15 + (float)sub_6ff698(v5,0);
}
