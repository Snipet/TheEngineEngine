import glob, random, statistics as st, re, sys
random.seed(20261231)
def readref(p):
    t=open(p).read().split()
    if not t or t[0]!='tee-combo-reference-2': return None
    n=int(t[1]); i=3; copies=[]
    try:
        for _ in range(n):
            ex=float.fromhex(t[i]); ne=int(t[i+1]); i+=2; ev={}
            for _ in range(ne):
                L=int(t[i]); i+=1
                # names may hold spaces: rebuild by chars
                name=[]; 
                while sum(len(x) for x in name)+max(0,len(name)-1)<L: name.append(t[i]); i+=1
                ev[' '.join(name)]=float.fromhex(t[i]); i+=1
            copies.append(ev)
    except Exception as e: return None
    if t[i]!='end': return None
    return copies
def med(x):
    s=sorted(x); n=len(s); return 0.5*(s[(n-1)//2]+s[n//2])
fs={80:[],20:[]}
nref={80:0,20:0}
for p in glob.glob('F/build-dev/combo-references/*.ref'):
    c=readref(p)
    if c is None or len(c) not in (80,81,20,21): continue
    N=80 if len(c)>=80 else 20; nref[N]+=1
    byev={}
    for ev in c:
        for e,x in ev.items():
            if e.startswith('#w ') or x<0: continue
            byev.setdefault(e,[]).append(x)
    for e,xs in byev.items():
        if len(xs)<N//2: continue
        m=med(xs)
        if m<=0: continue
        for size,tag in ((len(xs),'full'),(len(xs)//2,'half')):
            for _ in range(200):
                fs[N].append((tag, med(random.choices(xs,k=size))/m))
print('references read: 80-copy',nref[80],' 20-copy',nref[20])
for N in (80,20):
    for tag in ('full','half'):
        d=sorted(abs(f-1) for t,f in fs[N] if t==tag)
        if d: print('refs of %d, %s (%d draws): |b/b0-1| median %.2f%%, 95th %.2f%%'%(N,tag,len(d),100*d[len(d)//2],100*d[int(.95*len(d))]))
import pickle; pickle.dump(fs,open('win/halfref-f.pkl','wb'))
