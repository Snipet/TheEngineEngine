import re,sys,os
B=os.environ['B']  # the points' directory, as for one.sh
def row(p,r):
    f=f'{B}/out/{p}-r{r}.log'
    if not os.path.exists(f): return None
    s=open(f).read()
    ref=re.search(r'excess over its copies \(dT[^)]*\): ([0-9. ]+);',s)
    copies=ref.group(1).split() if ref else []
    m=None if r==1 else (re.search(r'\| (?:FAILED|ok|passed|known)[^|]*\| excess ([0-9.]+) of ([0-9.]+)',s) or re.search(r'excess ([0-9.]+) of ([0-9.]+)',s))
    if r==1:
        w=re.search(r'^window \| \+0\.00 \| shift 2-3 \| ([0-9.]+) \| [0-9.]+ \| \w+ \| ([0-9.]+) \|',s,re.M)
        if not w: return ('?',)
        ex,bd=float(w.group(1)),float(w.group(2))
    elif m: ex,bd=float(m.group(1)),float(m.group(2))
    else:
        w=[(float(a),float(b)) for a,b in re.findall(r'^window \| \+0\.00 \| [^|]+\| ([0-9.]+) \| [0-9.]+ \| \w+ \| ([0-9.]+) \|',s,re.M)]
        if not w: return ('?',s[-200:].replace('\n',' '))
        ex,bd=max(w,key=lambda t:t[0]/t[1])
    return ex,bd,copies
pts=[l.split()[0] for l in open(f'{B}/points.txt')]
sel=sys.argv[1:] or pts
for p in sel:
    out=[]
    for r in range(1,13):
        v=row(p,r)
        out.append('-' if v is None else (f'{v[0]:.2f}/{v[1]:.2f}={v[0]/v[1]:.2f}' if v[0]!='?' else 'ERR'))
    print(p,' '.join(out))
