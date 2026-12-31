# the span question: for each timing-hung row, its verdict by v4's stages (5, 15, 40; red when the interval's low end
# is over 1 + w) with copies drawn over a span of timings about a centre c (a sim that moved the shift by c)
import glob,random,statistics as st,collections as cl,re,sys
random.seed(7); W=0.04; N=4000
S=sys.argv[1]   # a folder holding proof/xphase-?.txt and proof/xphaseflat.txt (the probe's own output)
rows={}
d=cl.defaultdict(lambda: cl.defaultdict(list))
for f in glob.glob(S+'proof/xphase-?.txt'):
    for l in open(f):
        if l.startswith('XP'):
            p=[x.strip() for x in l.split('|')]
            for kv in p[5].strip(';').split(';'):
                if '=' in kv:
                    k,v=kv.strip().split('='); d[(p[1],p[2],k)][round(float(p[3]),3)].append(float(v))
for l in open(S+'proof/xphaseflat.txt'):
    if l.startswith('XP'):
        p=[x.strip() for x in l.split('|')]
        for kv in p[5].strip(';').split(';'):
            if '=' in kv:
                k,v=kv.strip().split('='); d[('as built','flat-plane-v8-39-twin-turbo',k)][round(float(p[3]),3)].append(float(v))
hung=[('boost.model+exhaust.model+sound.model','turbo-six-mild','shift 2-3'),('boost.model+fuel.model+ecu.model','turbo-six-mild','lift'),
('boost.model+sound.model+voices.model','turbo-six-mild','shift 2-3'),('engine.custom+boost.model+exhaust.model','turbo-six-mild','lift'),
('engine.custom+boost.model+sound.model','turbo-six-mild','lift'),('engine.custom+exhaust.model+ecu.model','small-four','shift 1-2'),
('engine.custom+valve.model+boost.model','turbo-six-mild','lift'),('engine.wallHeat+boost.model+ecu.model','turbo-six-mild','lift'),
('as built','flat-plane-v8-39-twin-turbo','shift 2-3')]
for h in hung: rows[' / '.join(h)]=d[h]
# X-097: D's sweep with the file (single draws at 144 timings), over its bound 2.4772
x=cl.defaultdict(list)
for l in open(sys.argv[2])   # docs/handoffs/probes/d-lift-timings.txt:
    if l.startswith('#') or not l.strip(): continue
    t=l.split('\t'); x[float(t[0])].append(float(t[5])/2.4772)
rows['X-097 (D\'s sweep, single draws)']=x
def verdict(draw):
    c=[draw() for _ in range(5)]
    if st.median(c)<=0.85: return 0,5
    c+=[draw() for _ in range(10)]; s=sorted(c)
    if s[3]>1+W: return 1,15
    if s[11]<1: return 0,15
    c+=[draw() for _ in range(25)]; s=sorted(c)
    return (1 if s[13]>1+W else 0),40
spans=[0.0,0.075,0.15,0.225]; cents=[-0.075,0.0,0.075]
print("row | span | P(red) at centre -0.075 / 0 / +0.075 | copies a night (mean) | pooled median at 0")
res={}
for name,tab in rows.items():
    ts=sorted(tab)
    for sp in spans:
        out=[];cost=[]
        for c in cents:
            sel=[t for t in ts if c-sp-1e-9<=t<=c+sp+1e-9] if sp>0 else [min(ts,key=lambda t:abs(t-c))]
            draw=lambda: random.choice(tab[random.choice(sel)])
            r=[verdict(draw) for _ in range(N)]
            out.append(sum(a for a,_ in r)/N); cost.append(st.mean(b for _,b in r))
        sel0=[t for t in ts if -sp-1e-9<=t<=sp+1e-9] if sp>0 else [min(ts,key=lambda t:abs(t))]
        pm=st.median([v for t in sel0 for v in tab[t]])
        res[(name,sp)]=(out,st.mean(cost),pm)
        print(f"{name} | +-{sp:.3f} | {out[0]:.2f} / {out[1]:.2f} / {out[2]:.2f} | {st.mean(cost):.1f} | {pm:.3f}")
import json; 
