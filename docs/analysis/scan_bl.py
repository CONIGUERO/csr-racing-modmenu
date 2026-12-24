#!/usr/bin/env python3
import sys, bisect, struct
so=open('work/lib/arm64-v8a/libil2cpp.so','rb')
TEXT_VA=0x5246a0; TEXT_OFF=0x5246a0; TEXT_SIZE=0xd28290
targets=set(int(x,16) for x in sys.argv[1:])
# load method starts and names
starts=[]; names={}
for line in open('work/method_map.txt'):
    parts=line.strip().split('\t')
    if len(parts)>=2:
        a=int(parts[0],16); starts.append(a); names[a]=parts[1]
# ensure sorted
pairs=sorted(names.items()); starts=[p[0] for p in pairs]; namelist=[p[1] for p in pairs]
res={t:[] for t in targets}
so.seek(TEXT_OFF)
data=so.read(TEXT_SIZE)
# scan 4-byte aligned
for i in range(0, len(data)-3, 4):
    w=struct.unpack_from('<I', data, i)[0]
    if (w & 0xFC000000) == 0x94000000: # BL
        imm=w & 0x03FFFFFF
        if imm & 0x02000000: imm -= 0x04000000
        pc=TEXT_VA+i
        tgt=pc + imm*4
        if tgt in res:
            idx=bisect.bisect_right(starts, pc)-1
            fn=namelist[idx] if idx>=0 else '?'
            fa=starts[idx] if idx>=0 else 0
            res[tgt].append((pc, fn, fa, pc-fa))
for t in sorted(targets):
    print(f'== target 0x{t:x} ==')
    for pc,fn,fa,off in res[t]:
        print(f'  0x{pc:x} in {fn} (0x{fa:x}+0x{off:x})')
