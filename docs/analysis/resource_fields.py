#!/usr/bin/env python3
import struct, re
from pathlib import Path

META = Path('work/assets/bin/Data/Managed/Metadata/global-metadata.dat')
SO = Path('work/lib/arm64-v8a/libil2cpp.so')
d = META.read_bytes()
so = open(SO, 'rb')

STR_OFF, STR_SIZE = 0x0383A8, 0xA7B68
FIELD_OFF, FIELD_SIZE = 0x367AE8, 0x5ABF0
TYPE_OFF, TYPE_SIZE = 0x3FCE28, 0x7D9B8
IMAGE_OFF, IMAGE_SIZE = 0x47D278, 0x380
FIELDOFF_PTR = 0x1915248
RELA_OFF, RELA_SIZE = 0x98d8, 0x517ba8
strblob = d[STR_OFF:STR_OFF+STR_SIZE]
def s(idx):
    if idx < 0 or idx >= len(strblob): return f'<bad:{idx}>'
    e = strblob.find(b'\0', idx)
    if e < 0: e = len(strblob)
    return strblob[idx:e].decode('utf-8', 'replace')
def v2off(v):
    if 0x1702000 <= v < 0x1702000+0x219df8:
        return v - 0x10000
    return v

n_types = TYPE_SIZE // 104
n_fields = FIELD_SIZE // 16
n_images = IMAGE_SIZE // 32

images=[]
for i in range(n_images):
    vals = struct.unpack_from('<8i', d, IMAGE_OFF + i*32)
    images.append((s(vals[0]), vals[2], vals[3]))
def img_for(ti):
    for n, st, cnt in images:
        if st <= ti < st+cnt: return n
    return ''

# parse relative relocations for fieldOffsets pointer array range
lo = FIELDOFF_PTR; hi = FIELDOFF_PTR + n_types*8
relocs={}
rela = d[:0]  # not in metadata
so.seek(RELA_OFF)
relbuf = so.read(RELA_SIZE)
for i in range(0, len(relbuf), 24):
    r_off, r_info, r_add = struct.unpack_from('<QQq', relbuf, i)
    if lo <= r_off < hi:
        relocs[r_off] = r_add

fields=[]
for i in range(n_fields):
    nameIdx, typeIdx, caIdx, token = struct.unpack_from('<4i', d, FIELD_OFF + i*16)
    fields.append((s(nameIdx), typeIdx, token))

pat = re.compile(r'(Fuel|SuperNit|CarUpgrade|OwnedCar|CarsOwned|PurchaseUpgrade|PlayerProfile|Nitrous|CarPhysicsSetupCreator|CarDatabase|CarData|CarModel|CarInfo|CarPhysics|Engine$|Car$|Currenc|CSRProduct|UnlimitedFuel)', re.I)
wanted_types = []
for ti in range(n_types):
    vals = struct.unpack_from('<20i', d, TYPE_OFF + ti*104)
    nameIdx, nsIdx = vals[0], vals[1]
    fieldStart, methodStart = vals[12], vals[13]
    mc, pc, fc, ec, ntc, vtc, ic, ioc = struct.unpack_from('<8H', d, TYPE_OFF + ti*104 + 80)
    tn, ns = s(nameIdx), s(nsIdx)
    full = (ns + '.' if ns else '') + tn
    if pat.search(full):
        wanted_types.append((ti, full, img_for(ti), fieldStart, fc, methodStart, mc))

# dump selected exact types detailed, and others just names if many
out=[]
for ti, full, img, fstart, fcount, mstart, mcount in wanted_types:
    out.append(f"TYPE {ti} [{img}] {full} fields={fcount} methods={mcount}")
    fptr = relocs.get(FIELDOFF_PTR + ti*8, 0)
    offs = None
    if fptr and fcount:
        try:
            so.seek(v2off(fptr))
            raw = so.read(4*fcount)
            offs = struct.unpack(f'<{fcount}i', raw)
        except Exception:
            offs = None
    for j in range(fcount):
        fi = fstart + j
        if 0 <= fi < len(fields):
            fn = fields[fi][0]
            off = offs[j] if offs is not None else None
            out.append(f"  +0x{off:x} {fn}" if off is not None else f"  {fn}")
Path('work/analysis/resource_fields.txt').write_text('\n'.join(out)+'\n')
print('types', n_types, 'relocs_in_range', len(relocs), 'matched', len(wanted_types), 'lines', len(out))
