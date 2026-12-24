void sub_7475c8(struct_0 *a0,unsigned int a1)
{
  long v1; // x8
  unsigned short v2; // w22
  void *v3; // pc | stack - 0x38 | x0 | x3 | x4
  unsigned long v4; // x0
  unsigned long v5; // x0
  long v6; // x0
  long *v7; // x0 | x20
  long v8; // x0 | x8
  unsigned long *v9; // x0
  unsigned long v10; // x0
  unsigned long *v11; // x0 | x2 | x21 | x8
  long v12; // x8 | x9
  int *v13; // x10
  unsigned long v14; // x11
  int *v15; // x11
  unsigned long v16; // x12
  
  if (a0->field_0x58)
    sub_7475c8(a0->field_0x58,a1);
  v3 = a0->field_0x10;
  v7 = a0->field_0x20;
  v11 = a0->field_0x28;
  sub_11a69c4(v11);
  if (sub_11ce614(v11) & 1) { // branch-flip
    if ((((short *)v11)[0x26] != -1) && (v7 == NULL || (!(*(unsigned char *)(*v7 + 0xed) & 1))) && (a0->field_0x18)) {
      v4 = sub_11ce600(v11);
      v5 = sub_118c730(sub_11ce67c(v11));
      if (v4 & 1) { // branch-flip
        if (v5 & 1) { // branch-flip
          v12 = *v7;
          if (*(unsigned short *)(v12 + 0x102)) {
            v14 = 0;
            v13 = (int *)(*(long *)(v12 + 0x98) + 8);
            do {
              if (*(long *)&v13[-2] == v11[3]) {
                v6 = v12 + (*v13 + (unsigned int)((unsigned short *)v11)[0x26]) * 0x10UL + 0x110;
                v10 = *(unsigned long *)(v6 + 8); // return-dupe
                v11 = (unsigned long *)sub_11a68f8(v10,v11);
                v3 = (void *)*v11;
                (*(void (*)(long *,unsigned int,unsigned long *))v3)(v7,a1,v11); // jump-as-call
                return;
              }
              v14 += 1;
              v13 = &v13[4];
            } while (v14 < *(unsigned short *)(v12 + 0x102));
          }
          v6 = sub_118e4b4(v7,v11[3],((unsigned short *)v11)[0x26]);
          v10 = *(unsigned long *)(v6 + 8);
        }
        else {
          v10 = *(unsigned long *)(*v7 + ((unsigned short *)v11)[0x26] * 0x10UL + 0x118);
        }
        v11 = (unsigned long *)sub_11a68f8(v10,v11);
        v3 = (void *)*v11;
      }
      else {
        v2 = ((unsigned short *)v11)[0x26];
        if (v5 & 1) { // branch-flip
          v8 = sub_11ce67c(v11);
          v12 = *v7;
          if (*(unsigned short *)(v12 + 0x102)) {
            v16 = 0;
            v15 = (int *)(*(long *)(v12 + 0x98) + 8);
            do {
              if (*(long *)&v15[-2] == v8) {
                v9 = (unsigned long *)(v12 + (*v15 + (unsigned int)v2) * 0x10UL + 0x110);
                v3 = (void *)*v9; // return-dupe
                v11 = (unsigned long *)v9[1];
                (*(void (*)(long *,unsigned int,unsigned long *))v3)(v7,a1,v11);
                return;
              }
              v16 += 1;
              v15 = &v15[4];
            } while (v16 < *(unsigned short *)(v12 + 0x102));
          }
          v9 = (unsigned long *)sub_118e4b4(v7,v8,v2);
          v3 = (void *)*v9;
          v11 = (unsigned long *)v9[1];
        }
        else {
          v1 = *v7 + v2 * 0x10UL;
          v3 = *(void **)(v1 + 0x110);
          v11 = *(unsigned long **)(v1 + 0x118);
        }
      }
    }
  }
  else {
    if (((char *)v11)[0x4e] != '\x01') {
      (*(void (*)(unsigned long,long *,unsigned int,unsigned long *))v3)(0,v7,a1,v11); // jump-as-call
      return;
    }
    v7 = NULL;
  }
  (*(void (*)(long *,unsigned int,unsigned long *))v3)(v7,a1,v11);
  return;
}
