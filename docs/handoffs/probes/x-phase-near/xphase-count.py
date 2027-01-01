import sys,glob,statistics as s,collections as c
tsv=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
want={(a,b,e) for a,b,e in (t[:3] for t in tsv) if a!='as built'}
d=c.defaultdict(list)
for f in sorted(glob.glob(sys.argv[2])):
    for l in open(f):
        if not l.startswith('XP'):continue
        p=[x.strip() for x in l.split('|')];combo,build,ph=p[1],p[2],float(p[3])
        for kv in p[5].strip(';').split(';'):
            if '=' not in kv:continue
            k,v=kv.strip().split('=');d[(combo,build,k)].append((ph,float(v)))
phs=[-0.3,-0.225,-0.15,-0.075,0.0,0.075,0.15,0.225,0.3]
n_over=n_over11=0;rows=[]
for key in sorted(want):
    v=d.get(key,[])
    med={ph:s.median([x for q,x in v if abs(q-ph)<1e-6]) for ph in phs if sum(abs(q-ph)<1e-6 for q,_ in v)==5}
    if len(med)<9: rows.append((key,None));continue
    over=[ph for ph in phs if med[ph]>1];over11=[ph for ph in phs if med[ph]>1.1]
    near=[x for q,x in v if abs(q)<=0.0751];allx=[x for _,x in v]
    rows.append((key,(med[0.0],len(over),len(over11),max(med.values()),s.median(near),s.median(allx),sum(x>1 for x in allx))))
    n_over+=bool(over);n_over11+=bool(over11)
print("row | event | t0 median of 5 | timings over 1 (of 9) | over 1.1 | worst timing | pooled +-0.075 (15) | pooled all (45) | draws over 1 (of 45)")
for key,r in rows:
    if r is None: print(' | '.join(key),'| incomplete');continue
    print(f"{key[0]} / {key[1]} | {key[2]} | {r[0]:.3f} | {r[1]} | {r[2]} | {r[3]:.3f} | {r[4]:.3f} | {r[5]:.3f} | {r[6]}")
done=sum(r is not None for _,r in rows)
print(f"row-events complete {done} of {len(rows)}; over 1 at some timing: {n_over}; over 1.1 at some timing: {n_over11}")
