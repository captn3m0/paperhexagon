#!/usr/bin/env python3
# gen_layout.py — dump a per-build DWARF layout map so the trace reads game state
# by MEMBER (not fixed offset), making the golden gate independent of the pinned
# layout. Writes tests/trace_layout.js (loaded by trace_common.js).
import re, subprocess, json, sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
BIN = sys.argv[1] if len(sys.argv)>1 else os.path.join(HERE, '..', 'dist', 'superhexagon')
NOISE = os.path.join(HERE, 'noise.txt')
OUT = os.path.join(HERE, 'trace_layout.js')
def dump(cls):
    out=subprocess.run(['gdb','-batch','-ex','set max-value-size unlimited',
                        '-ex',f'ptype /o {cls}',BIN],capture_output=True,text=True).stdout.splitlines()
    stack=[[]]; oi=[None]
    for l in out[1:]:
        mem=re.match(r'/\*\s*(\d+)\s*\|\s*(\d+)\s*\*/\s+(.+?)\s+([A-Za-z_]\w*)(\[(\d+)\])?;\s*$',l)
        opens=l.rstrip().endswith('{'); closem=re.match(r'\s*\}\s*([A-Za-z_]\w*)?\s*;',l)
        if opens:
            m=re.match(r'/\*\s*(\d+)\s*\|\s*(\d+)\s*\*/\s*(.*?)\s*\{',l)
            oi.append((int(m.group(1)),int(m.group(2)),m.group(3)) if m else None); stack.append([])
        elif closem:
            fr=stack.pop(); o=oi.pop()
            if closem.group(1) is None: stack[-1].extend(fr)
            elif o: stack[-1].append((o[0],o[1],closem.group(1),o[2] or 'agg',1))
        elif mem:
            stack[-1].append((int(mem.group(1)),int(mem.group(2)),mem.group(4),mem.group(3).strip(),
                              int(mem.group(6)) if mem.group(6) else 1))
    return sorted(stack[0])
def off_of(rows,name):
    for o,sz,n,t,c in rows:
        if n==name: return o,sz
    return None,None
gc=dump('gameclass'); gfx=dump('graphicsclass'); shx=dump('superhex'); en=dump('enemyclass')
gc_base=off_of(shx,'_gc')[0]; gfx_base=off_of(shx,'_gfx')[0]
def kind(t): return 'd' if 'double' in t else ('c' if t.strip() in ('char','unsigned char','_Bool') else 'i')
# window definitions (member-name lists) derived from the ORIGINAL raw ranges
RAW_WINDOWS=[('gA','gc',0x0,0x60),('gB','gc',0xe0,0x150),('gW','gc',0x2860,0x28f0),
  ('gS','gc',0x5380,0x55a0),('xP','gfx',0x29f0,0x2a00),('xV','gfx',0x87e8,0x87f0),
  ('gX','gc',0x2928,0x2970),('gY','gc',0x3288,0x32d0),('gF','gc',0x5588,0x55a0),
  ('gZ','gc',0x3be8,0x3c30),('gSX','gc',0x49f8,0x4a40)]
rows={'gc':gc,'gfx':gfx}
windows=[]
for key,base,o0,o1 in RAW_WINDOWS:
    mems=[[n,o,sz,c,kind(t)] for o,sz,n,t,c in rows[base] if o0<=o<o1]
    windows.append({'key':key,'base':base,'members':mems})
enc,ens=off_of(gc,'enemies'); ensize=en[-1][0]+en[-1][1] if en else 0x14
countoff=off_of(gc,'enemy_count')[0]
layout={'bases':{'gc':gc_base,'gfx':gfx_base},'windows':windows,
        'enemies':{'off':enc,'stride':(en[0][1] if en else 0x14) if False else 0x14,
                   'countOff':countoff,'slots':500,'detailCap':32}}
# enemyclass stride = its size
layout['enemies']['stride']=(ens//500 if ens else 0x14)
# fake_timer hook fields (gameclass members) + noise re-expressed as member names
def offn(rows,name):
    for o,sz,n,t,c in rows:
        if n==name: return o
    return None
layout['hook']={'pulse':offn(gc,'start_pulse'),'timer':offn(gc,'current_time'),'stage':offn(gc,'curstage')}
# noise = fields that can never match run-to-run or across layouts:
#  (1) heap-pointer members (std::string / vector / raw pointers) -- process-unique
#  (2) draw-derived geometry buffers -- rendering scratch, not update() logic state
# Both are expressed as MEMBER names (whole array -> [*]) so they survive relayout.
HEAP_RE=re.compile(r'string|vector|_Rb_tree|map<|\bset<|ofPtr|shared_ptr|\*')
# pad/scratch members (naming convention _pNN / _padNN) are never behavioral
# state we want to anchor -- real fields get NAMED out of them. Noising them
# lets the layout-freeing refactor retype pads (char[] -> int[] etc.) without
# spuriously diverging the frozen golden, while named members stay compared.
PAD_RE=re.compile(r'^_p(ad)?[0-9A-Za-z_]')   # _pNN _padNN _p_NN _pg1 _ph ... (no real gc/gfx member starts with _p)
# element count exactly as snapshot() reads a member (must match verify.py flatten,
# which emits name[i] when >1 element, bare name otherwise).
def nelem(sz,t): k=kind(t); return sz if k=='c' else (sz//8 if k=='d' else sz//4)
def wild(base,n,sz,t): return f'{base}.{n}[*]' if nelem(sz,t)>1 else f'{base}.{n}'
noise=[]
for base,rows in (('gc',gc),('gfx',gfx)):
    for o,sz,n,t,c in rows:
        if HEAP_RE.search(t) or PAD_RE.match(n): noise.append(wild(base,n,sz,t))
try:
    for line in open(NOISE):
        line=line.split('#')[0].strip()
        if not line: continue
        m=re.match(r'(gc|gfx)\+(0x[0-9a-f]+)',line)
        if m:
            base=m.group(1); off=int(m.group(2),16); r=gc if base=='gc' else gfx
            for o,sz,n,t,c in r:
                if o<=off<o+sz: noise.append(wild(base,n,sz,t)); break
except FileNotFoundError: pass
layout['noise']=sorted(set(noise))
open(OUT,'w').write('globalThis.TRACE_LAYOUT = '+json.dumps(layout)+';\n')
print(f"trace_layout.js: gc@{gc_base} gfx@{gfx_base} enemies@{enc} stride={layout['enemies']['stride']} countOff={countoff}, {sum(len(w['members']) for w in windows)} window members")
