#!/usr/bin/env python3
import struct, sys
from pathlib import Path

META = Path('work/assets/bin/Data/Managed/Metadata/global-metadata.dat')
SO = Path('work/lib/arm64-v8a/libil2cpp.so')
d = META.read_bytes()
so = SO.read_bytes()

STR_OFF, STR_SIZE = 0x0383A8, 0xA7B68
FIELD_OFF, FIELD_SIZE = 0x367AE8, 0x5ABF0
TYPE_OFF, TYPE_SIZE = 0x3FCE28, 0x7D9B8
FIELDOFF_PTR = 0x1915248

strblob = d[STR_OFF:STR_OFF+STR_SIZE]
def s(idx):
    if idx < 0 or idx >= len(strblob): return f'<bad:{idx}>'
    e = strblob.find(b'\0', idx)
    if e < 0: e = len(strblob)
    return strblob[idx:e].decode('utf-8', 'replace')

n_types = TYPE_SIZE // 104
n_fields = FIELD_SIZE // 16

images = []
IMAGE_OFF, IMAGE_SIZE = 0x47D278, 0x380
for i in range(IMAGE_SIZE//32):
    vals = struct.unpack_from('<8i', d, IMAGE_OFF + i*32)
    images.append((s(vals[0]), vals[2], vals[3]))
def image_for_type(ti):
    for name, ts, tc in images:
        if ts <= ti < ts+tc: return name
    return ''

wanted = set(sys.argv[1:])
# Parse .rela.dyn to resolve relocated pointers in .data/.data.rel.ro
rela_off, rela_size = 0x98d8, 0x517ba8
relocs = {}
for ro, ri, ra in struct.iter_unpack('<QQq', so[rela_off:rela_off+rela_size]):
    if FIELDOFF_PTR <= ro < FIELDOFF_PTR + n_types*8:
        relocs[ro] = ra
def v2off(v):
    if v >= 0x1712000 and v < 0x192be00:
        return v - 0x10000
    return v
for ti in range(n_types):
    vals = struct.unpack_from('<20i8H2I', d, TYPE_OFF + ti*104)
    nameIdx, nsIdx = vals[0], vals[1]
    name = s(nameIdx); ns = s(nsIdx)
    fieldStart = vals[12]; fieldCount = vals[22]
    parent = vals[6]
    full = f'{ns}.{name}' if ns else name
    if name not in wanted and full not in wanted: continue
    print(f'=== TYPE {ti} {image_for_type(ti)} {full} parent={parent} fields={fieldCount} ===')
    try:
        fptr = relocs.get(FIELDOFF_PTR + ti*8, 0)
    except Exception:
        fptr = 0
    for k in range(fieldCount):
        fi = fieldStart + k
        if fi >= n_fields: break
        fnameIdx, ftypeIdx, caIdx, token = struct.unpack_from('<4i', d, FIELD_OFF + fi*16)
        fname = s(fnameIdx)
        off = struct.unpack_from('<i', so, v2off(fptr) + k*4)[0] if fptr else None
        if off is not None:
            print(f'  +0x{off:03x}  {fname}  (fieldIdx={fi}, typeIdx={ftypeIdx}, tok=0x{token:x})')
        else:
            print(f'  ???  {fname}')
