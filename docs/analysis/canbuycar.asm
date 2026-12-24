00000000005246a0 <.text>:
  6185a0: a9bc5ff8     	stp	x24, x23, [sp, #-0x40]!
  6185a4: a90157f6     	stp	x22, x21, [sp, #0x10]
  6185a8: a9024ff4     	stp	x20, x19, [sp, #0x20]
  6185ac: a9037bfd     	stp	x29, x30, [sp, #0x30]
  6185b0: 9100c3fd     	add	x29, sp, #0x30
  6185b4: d0009a33     	adrp	x19, 0x195e000
  6185b8: 394a0268     	ldrb	w8, [x19, #0x280]
  6185bc: 2a0403f5     	mov	w21, w4
  6185c0: aa0303f6     	mov	x22, x3
  6185c4: aa0203f8     	mov	x24, x2
  6185c8: aa0103f7     	mov	x23, x1
  6185cc: aa0003f4     	mov	x20, x0
  6185d0: 370000e8     	tbnz	w8, #0x0, 0x6185ec <.text+0xf3f4c>
  6185d4: 90009468     	adrp	x8, 0x18a4000
  6185d8: f946ed08     	ldr	x8, [x8, #0xdd8]
  6185dc: b9400100     	ldr	w0, [x8]
  6185e0: 942df303     	bl	0x11951ec <_ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs+0x53dc>
  6185e4: 320003e8     	orr	w8, wzr, #0x1
  6185e8: 390a0268     	strb	w8, [x19, #0x280]
  6185ec: b00093a8     	adrp	x8, 0x188d000
  6185f0: f943e508     	ldr	x8, [x8, #0x7c8]
  6185f4: f9400100     	ldr	x0, [x8]
  6185f8: 942ec75c     	bl	0x11ca368 <_ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE8_M_eraseEPSt13_Rb_tree_nodeISsE+0xb274>
  6185fc: aa1f03e1     	mov	x1, xzr
  618600: aa0003f3     	mov	x19, x0
  618604: 9408e7bc     	bl	0x8524f4 <.text+0x32de54>
  618608: b5000053     	cbnz	x19, 0x618610 <.text+0xf3f70>
  61860c: 942e946c     	bl	0x11bd7bc <_ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPcSt6vectorIcSaIcEEEEEES2_T_S7_RKS4_St20forward_iterator_tag+0x1034>
  618610: f9000a78     	str	x24, [x19, #0x10]
  618614: 71001abf     	cmp	w21, #0x6
  618618: 54000b60     	b.eq	0x618784 <.text+0xf40e4>
  61861c: b0009408     	adrp	x8, 0x1899000
  618620: f945d108     	ldr	x8, [x8, #0xba0]
  618624: f9400100     	ldr	x0, [x8]
  618628: 39442808     	ldrb	w8, [x0, #0x10a]
  61862c: 36000088     	tbz	w8, #0x0, 0x61863c <.text+0xf3f9c>
  618630: b940bc08     	ldr	w8, [x0, #0xbc]
  618634: 35000048     	cbnz	w8, 0x61863c <.text+0xf3f9c>
  618638: 942e3ae7     	bl	0x11a71d4 <_ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs+0x173c4>
  61863c: aa1f03e0     	mov	x0, xzr
  618640: aa1f03e2     	mov	x2, xzr
  618644: aa1703e1     	mov	x1, x23
  618648: aa1f03e3     	mov	x3, xzr
  61864c: 942c1875     	bl	0x111e820 <.text+0xbfa180>
  618650: 360000e0     	tbz	w0, #0x0, 0x61866c <.text+0xf3fcc>
  618654: b4000137     	cbz	x23, 0x618678 <.text+0xf3fd8>
  618658: aa1f03e1     	mov	x1, xzr
  61865c: aa1703e0     	mov	x0, x23
  618660: 94049ce2     	bl	0x73f9e8 <.text+0x21b348>
  618664: 2a0003f8     	mov	w24, w0
  618668: 1400000a     	b	0x618690 <.text+0xf3ff0>
  61866c: 2a1f03f7     	mov	w23, wzr
  618670: 2a1f03f8     	mov	w24, wzr
  618674: 1400000b     	b	0x6186a0 <.text+0xf4000>
  618678: 942e9451     	bl	0x11bd7bc <_ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPcSt6vectorIcSaIcEEEEEES2_T_S7_RKS4_St20forward_iterator_tag+0x1034>
  61867c: aa1f03e0     	mov	x0, xzr
  618680: aa1f03e1     	mov	x1, xzr
  618684: 94049cd9     	bl	0x73f9e8 <.text+0x21b348>
  618688: 2a0003f8     	mov	w24, w0
  61868c: 942e944c     	bl	0x11bd7bc <_ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPcSt6vectorIcSaIcEEEEEES2_T_S7_RKS4_St20forward_iterator_tag+0x1034>
  618690: aa1f03e1     	mov	x1, xzr
  618694: aa1703e0     	mov	x0, x23
  618698: 94049cfc     	bl	0x73fa88 <.text+0x21b3e8>
  61869c: 2a0003f7     	mov	w23, w0
  6186a0: b40000f6     	cbz	x22, 0x6186bc <.text+0xf401c>
  6186a4: f94002c8     	ldr	x8, [x22]
  6186a8: aa1603e0     	mov	x0, x22
  6186ac: a9550509     	ldp	x9, x1, [x8, #0x150]
  6186b0: d63f0120     	blr	x9
  6186b4: 2a0003f7     	mov	w23, w0
  6186b8: 2a1f03f8     	mov	w24, wzr
  6186bc: aa1403e0     	mov	x0, x20
  6186c0: 97fff216     	bl	0x614f18 <.text+0xf0878>
  6186c4: 710006bf     	cmp	w21, #0x1
  6186c8: 540000a1     	b.ne	0x6186dc <.text+0xf403c>
  6186cc: 6b18001f     	cmp	w0, w24
  6186d0: 5400006a     	b.ge	0x6186dc <.text+0xf403c>
  6186d4: 321f03e0     	orr	w0, wzr, #0x2
  6186d8: 1400002c     	b	0x618788 <.text+0xf40e8>
  6186dc: aa1403e0     	mov	x0, x20
  6186e0: 97fff1c1     	bl	0x614de4 <.text+0xf0744>
  6186e4: 71000abf     	cmp	w21, #0x2
  6186e8: 540000a1     	b.ne	0x6186fc <.text+0xf405c>
  6186ec: 6b17001f     	cmp	w0, w23
  6186f0: 5400006a     	b.ge	0x6186fc <.text+0xf405c>
  6186f4: 320007e0     	orr	w0, wzr, #0x3
  6186f8: 14000024     	b	0x618788 <.text+0xf40e8>
  6186fc: f9400e95     	ldr	x21, [x20, #0x18]
  618700: b5000055     	cbnz	x21, 0x618708 <.text+0xf4068>
  618704: 942e942e     	bl	0x11bd7bc <_ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPcSt6vectorIcSaIcEEEEEES2_T_S7_RKS4_St20forward_iterator_tag+0x1034>
  618708: 394892a8     	ldrb	w8, [x21, #0x224]
  61870c: 340003c8     	cbz	w8, 0x618784 <.text+0xf40e4>
  618710: f9400e94     	ldr	x20, [x20, #0x18]
  618714: b5000054     	cbnz	x20, 0x61871c <.text+0xf407c>
  618718: 942e9429     	bl	0x11bd7bc <_ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPcSt6vectorIcSaIcEEEEEES2_T_S7_RKS4_St20forward_iterator_tag+0x1034>
  61871c: b0009328     	adrp	x8, 0x187d000
  618720: f0009409     	adrp	x9, 0x189b000
  618724: f9415694     	ldr	x20, [x20, #0x2a8]
  618728: f942c108     	ldr	x8, [x8, #0x580]
  61872c: f9477929     	ldr	x9, [x9, #0xef0]
  618730: f9400116     	ldr	x22, [x8]
  618734: f9400120     	ldr	x0, [x9]
  618738: 942ec70c     	bl	0x11ca368 <_ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE8_M_eraseEPSt13_Rb_tree_nodeISsE+0xb274>
  61873c: 90009288     	adrp	x8, 0x1868000
  618740: f940f908     	ldr	x8, [x8, #0x1f0]
  618744: aa1303e1     	mov	x1, x19
  618748: aa1603e2     	mov	x2, x22
  61874c: aa0003f5     	mov	x21, x0
  618750: f9400103     	ldr	x3, [x8]
  618754: 94215f64     	bl	0xe704e4 <.text+0x94be44>
  618758: b5000054     	cbnz	x20, 0x618760 <.text+0xf40c0>
  61875c: 942e9418     	bl	0x11bd7bc <_ZNSs12_S_constructIN9__gnu_cxx17__normal_iteratorIPcSt6vectorIcSaIcEEEEEES2_T_S7_RKS4_St20forward_iterator_tag+0x1034>
  618760: 90009348     	adrp	x8, 0x1880000
  618764: f947d908     	ldr	x8, [x8, #0xfb0]
  618768: aa1403e0     	mov	x0, x20
  61876c: aa1503e1     	mov	x1, x21
  618770: f9400102     	ldr	x2, [x8]
  618774: 942a559b     	bl	0x10adde0 <.text+0xb89740>
  618778: f100001f     	cmp	x0, #0x0
  61877c: 1a9f07e0     	cset	w0, ne
  618780: 14000002     	b	0x618788 <.text+0xf40e8>
  618784: 2a1f03e0     	mov	w0, wzr
  618788: a9437bfd     	ldp	x29, x30, [sp, #0x30]
  61878c: a9424ff4     	ldp	x20, x19, [sp, #0x20]
  618790: a94157f6     	ldp	x22, x21, [sp, #0x10]
  618794: a8c45ff8     	ldp	x24, x23, [sp], #0x40
  618798: d65f03c0     	ret
