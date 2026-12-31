import sys, random, pickle, math
L=sys.argv[1]; T=int(sys.argv[2]); random.seed(11)
fs=pickle.load(open('win/halfref-f.pkl','rb'))
F80b=[f for t,f in fs[80] if t=='full']
def fdraw(mode):
    if mode=='held': return 1.0
    if mode=='boot': return random.choice(F80b)
    if mode=='wide': return 1+1.65*(random.choice(F80b)-1)
    z=random.gauss(0,1); c=sum(random.gauss(0,1)**2 for _ in range(4))/4
    return 1+0.0216*z/math.sqrt(c)
held=set()
for ln in open(L):
    if ln.startswith('combo |') and 'known findings only' in ln:
        p=[x.strip() for x in ln.split('|')]; held.add(' / '.join(p[1:4]))
    if ln.startswith('BIMODAL |'): held.add('B:'+ln.split('|')[1].split(':')[0].strip())
def med(x):
    s=sorted(x); n=len(s); return 0.5*(s[(n-1)//2]+s[n//2])
rows=[]
for ln in open(L):
    if not ln.startswith('copies |'): continue
    p=[x.strip() for x in ln.split('|')]
    nm=' / '.join(p[1:5])
    if ' / '.join(p[1:4]) in held or 'B:'+nm in held: continue
    b=float(p[5].split()[1]); v=[float(x)/b for x in p[6].split()]
    if med(v)<0.80: continue
    rows.append((nm,v))
def stage(s,w):
    s=sorted(s); lo,hi=(s[13],s[26]) if len(s)>=40 else (s[3],s[11])
    return 'red' if lo>1+w else ('under' if hi<1 else 'undec')
def judge(d,w):   # v4: returns (verdict, copies used)
    if d[0]<=0.80: return 'pass',d[:1]
    if max(d[:5])<=1: return 'pass',d[:5]
    if med(d[:5])<=0.85: return 'pass',d[:5]
    st=stage(d[:15],w)
    if st!='undec': return st,d[:15]
    return stage(d,w),d
print('row-events at median 0.80 or over:',len(rows))
for W in (0.02,0.065):
    out=[]
    for mode in ('held','boot','wide','t4'):
        bare=mech=only1=0
        for t in range(T):
            nb=nm_=n1=0
            for nm,v in rows:
                # the list night
                fA=fdraw(mode); dA=[x/fA for x in random.choices(v,k=40)]
                vA,cA=judge(dA,W)
                filed=med(cA) if vA in ('red','undec') and med(cA)>1 else None
                # the test night
                fB=fdraw(mode); base=random.choices(v,k=40); dB=[x/fB for x in base]
                vB,cB=judge(dB,W)
                if vB!='red': continue
                nb+=1
                if filed is not None and med(cB)<=filed*4/3: continue
                n1+=1
                fC=1+(fdraw(mode)-1)/2
                dC=[x/fC for x in base]
                if judge(dC,W)[0]=='red': nm_+=1
            bare+=nb>0; only1+=n1>0; mech+=nm_>0
        out.append('%s: bare %.1f%%, (1) %.1f%%, (1)+(2) %.1f%%'%(mode,100*bare/T,100*only1/T,100*mech/T))
    print('width',W,' | '.join(out))
