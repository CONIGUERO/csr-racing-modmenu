#!/usr/bin/env python3
import struct, re, sys
from pathlib import Path
META=Path('work/assets/bin/Data/Managed/Metadata/global-metadata.dat')
SO=Path('work/lib/arm64-v8a/libil2cpp.so')
d=META.read_bytes(); so=open(SO,'rb')
STR_OFF,STR_SIZE=0x0383A8,0xA7B68
FIELD_OFF,FIELD_SIZE=0x367AE8,0x5ABF0
TYPE_OFF,TYPE_SIZE=0x3FCE28,0x7D9B8
IMAGE_OFF,IMAGE_SIZE=0x47D278,0x380
FIELDOFF_PTR=0x1915248; RELA_OFF,RELA_SIZE=0x98d8,0x517ba8
strblob=d[STR_OFF:STR_OFF+STR_SIZE]
def s(i):
    if i<0 or i>=len(strblob): return f'<bad:{i}>'
    e=strblob.find(b'\0',i); e=len(strblob) if e<0 else e
    return strblob[i:e].decode('utf8','replace')
def v2off(v): return v-0x10000 if 0x1702000<=v<0x1702000+0x219df8 else v
n_types=TYPE_SIZE//104; n_fields=FIELD_SIZE//16; n_images=IMAGE_SIZE//32
images=[]
for i in range(n_images):
    v=struct.unpack_from('<8i',d,IMAGE_OFF+i*32); images.append((s(v[0]),v[2],v[3]))
def img_for(ti):
    for n,st,c in images:
        if st<=ti<st+c: return n
    return ''
fields=[]
for i in range(n_fields):
    ni,ty,ca,tok=struct.unpack_from('<4i',d,FIELD_OFF+i*16); fields.append(s(ni))
lo=FIELDOFF_PTR; hi=lo+n_types*8; relocs={}
so.seek(RELA_OFF); relbuf=so.read(RELA_SIZE)
for i in range(0,len(relbuf),24):
    ro,ri,ra=struct.unpack_from('<QQq',relbuf,i)
    if lo<=ro<hi: relocs[ro]=ra
pat=re.compile(sys.argv[1],re.I)
out=[]
for ti in range(n_types):
    v=struct.unpack_from('<20i',d,TYPE_OFF+ti*104)
    tn,ns=s(v[0]),s(v[1]); fstart=v[12]; mstart=v[13]
    mc,pc,fc,ec,ntc,vtc,ic,ioc=struct.unpack_from('<8H',d,TYPE_OFF+ti*104+80)
    full=(ns+'.' if ns else '')+tn
    if not pat.search(full): continue
    out.append(f"TYPE {ti} [{img_for(ti)}] {full} fields={fc} methods={mc}")
    fptr=relocs.get(FIELDOFF_PTR+ti*8,0); offs=None
    if fptr and fc:
        so.seek(v2off(fptr)); raw=so.read(4*fc)
        if len(raw)==4*fc: offs=struct.unpack(f'<{fc}i',raw)
    for j in range(fc):
        fi=fstart+j
        if 0<=fi<len(fields):
            out.append(f"  +0x{offs[j]:x} {fields[fi]}" if offs is not None else f"  {fields[fi]}")
outfile=sys.argv[2] if len(sys.argv)>2 else 'work/analysis/resource_types_extra.txt'
Path(outfile).write_text('\n'.join(out)+'\n')
print('lines',len(out))
