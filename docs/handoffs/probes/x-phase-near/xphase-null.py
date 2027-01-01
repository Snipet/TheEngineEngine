import sys,glob,random,statistics as s,collections as c
random.seed(31)
tsv=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
want=sorted({tuple(t[:3]) for t in tsv if t[0]!='as built'})
d=c.defaultdict(list)
for f in glob.glob(sys.argv[2]):
    for l in open(f):
        if not l.startswith('XP'):continue
        p=[x.strip() for x in l.split('|')]
        for kv in p[5].strip(';').split(';'):
            if '=' in kv:
                k,v=kv.strip().split('=');d[(p[1],p[2],k)].append((float(p[3]),float(v)))
phs=sorted({q for v in d.values() for q,_ in v})
tot=dict(t0=0,pool=0,obs_any=0,obs11=0)
print("row | event | t0 | pooled 45 | timings over 1: seen, shuffled mean | p (shuffled >= seen) | spread of 9 medians: seen, shuffled")
for key in want:
    v=d[key]; x=[b for _,b in v]
    def meds(lab):
        return [s.median([b for (q,b) in lab if q==ph]) for ph in phs]
    m=meds(v); seen=sum(z>1 for z in m); spread=max(m)-min(m)
    sh=[];sp=[]
    for _ in range(2000):
        xx=x[:];random.shuffle(xx);lab=list(zip([q for q,_ in v],xx));mm=meds(lab)
        sh.append(sum(z>1 for z in mm));sp.append(max(mm)-min(mm))
    p=sum(z>=seen for z in sh)/len(sh); ps=sum(z>=spread for z in sp)/len(sp)
    t0=s.median([b for q,b in v if q==0.0])
    print(f"{key[0]} / {key[1]} | {key[2]} | {t0:.3f} | {s.median(x):.3f} | {seen}, {s.mean(sh):.1f} | {p:.3f} | {spread:.3f}, {s.mean(sp):.3f} (p {ps:.3f})")
