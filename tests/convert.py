import re, sys
# load tables: class -> list of (off, name, type, stride, cnt)
tables={}
cur=None
for line in open(sys.argv[1]):
    m=re.match(r'### (\w+)', line)
    if m: cur=m.group(1); tables[cur]=[]; continue
    m=re.match(r'0x([0-9a-f]+)\t(\w+)(?:\[(\d+)\])?\t(.+?)(?:\tstride=0x([0-9a-f]+))?$', line.rstrip())
    if m and cur:
        off=int(m.group(1),16); name=m.group(2); cnt=int(m.group(3)) if m.group(3) else 1
        typ=m.group(4).strip(); stride=int(m.group(5),16) if m.group(5) else 0
        tables[cur].append((off,name,typ,stride,cnt))

def norm(t):
    t=t.strip().replace('unsigned ','u')
    return {'uint':'uint','int':'int','double':'double','float':'float','char':'char',
            'uchar':'uchar','byte':'uchar','short':'short','ushort':'ushort'}.get(t,t)

def lookup(cls, off, ctype):
    """return member-access string for *(ctype*)(ptr+off) or None."""
    for moff,name,mtyp,stride,cnt in tables.get(cls,[]):
        span = stride*cnt if cnt>1 else _sizeof(mtyp)
        if moff <= off < moff+max(span,1):
            if cnt>1:
                if (off-moff)%stride!=0: return None
                k=(off-moff)//stride
                if norm(mtyp)!=norm(ctype): return None
                return f'{name}[{k}]'
            else:
                if off!=moff or norm(mtyp)!=norm(ctype): return None
                return name
    return None

def _sizeof(t):
    return {'int':4,'unsigned int':4,'uint':4,'float':4,'double':8,'char':1,
            'unsigned char':1,'std::string':8,'bool':1,'short':2}.get(t.strip(),4)

def convert(text, ptrmap, aliasmap):
    used=set()
    # 1) value cast: *(TYPE *)(PTR + 0xNN)
    def vrepl(m):
        ctype,ptr,off=m.group(1).strip(),m.group(2),int(m.group(3),16)
        cls=ptrmap.get(ptr); 
        if not cls: return m.group(0)
        acc=lookup(cls,off,ctype)
        if acc is None: return m.group(0)
        used.add(ptr); return f'{aliasmap[ptr]}->{acc}'
    text=re.sub(r'\*\(([A-Za-z_][A-Za-z_0-9 ]*?) \*\)\((self|param_\d) \+ (0x[0-9a-f]+)\)', vrepl, text)
    # 2) method/pointer cast: ((CLASS *)(PTR))  and (CLASS *)(PTR)
    def mrepl(m):
        ptr=m.group(1); cls=ptrmap.get(ptr)
        if not cls: return m.group(0)
        used.add(ptr); return aliasmap[ptr]
    text=re.sub(r'\(\([A-Za-z_]\w* \*\)\((self|param_\d)\)\)', mrepl, text)
    # 3) char index: PTR[0xNN]
    def crepl(m):
        ptr,off=m.group(1),int(m.group(2),16); cls=ptrmap.get(ptr)
        if not cls: return m.group(0)
        acc=lookup(cls,off,'char') or lookup(cls,off,'unsigned char')
        if acc is None: return m.group(0)
        used.add(ptr); return f'{aliasmap[ptr]}->{acc}'
    text=re.sub(r'\b(self|param_\d)\[(0x[0-9a-f]+)\]', crepl, text)
    # 4) offset-0 value cast: *(TYPE *)PTR
    def zrepl(m):
        ctype,ptr=m.group(1).strip(),m.group(2); cls=ptrmap.get(ptr)
        if not cls: return m.group(0)
        acc=lookup(cls,0,ctype)
        if acc is None: return m.group(0)
        used.add(ptr); return f'{aliasmap[ptr]}->{acc}'
    text=re.sub(r'\*\(([A-Za-z_][A-Za-z_0-9 ]*?) \*\)(self|param_\d)(?!\w)', zrepl, text)
    return text, used

if __name__=='__main__':
    fn, start, end = sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
    # ptrmap: pairs like self=gameclass,param_1=graphicsclass
    ptrmap=dict(p.split('=') for p in sys.argv[5].split(','))
    CLSA={'gameclass':'gc','graphicsclass':'gfx','helpclass':'help','musicclass':'music','deviceclass':'dev','enemyclass':'en'}
    aliasmap={ptr: CLSA.get(cls, cls[:3]) for ptr,cls in ptrmap.items()}
    lines=open(fn).read().split('\n')
    body='\n'.join(lines[start-1:end])
    n_before=len(re.findall(r'\*\([A-Za-z_][A-Za-z_0-9 ]*? \*\)\((self|param_\d) \+ 0x',body))
    newbody, used = convert(body, ptrmap, aliasmap)
    n_after=len(re.findall(r'\*\([A-Za-z_][A-Za-z_0-9 ]*? \*\)\((self|param_\d) \+ 0x',newbody))
    # insert aliases after the opening brace line (first line ends with '{')
    nb=newbody.split('\n')
    for i,l in enumerate(nb):
        if l.rstrip().endswith('{'):
            decls=[f'    {c} *{aliasmap[p]} = ({c} *){p};' for p,c in ptrmap.items() if p in used and aliasmap[p] not in ' '.join(nb[i+1:i+3])]
            nb[i+1:i+1]=decls; break
    lines[start-1:end]=nb
    open(fn,'w').write('\n'.join(lines))
    print(f"converted {n_before-n_after}/{n_before} offset casts; {n_after} residual; aliases for {sorted(used)}")
