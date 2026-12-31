import re,sys,numpy as np
from collections import Counter
D='../x-coin-model/'
rng=np.random.default_rng(int(sys.argv[1])); T=int(sys.argv[2]); FL=sys.argv[3]=='1'
sc=[]
for l in open(D+'bound-scatter-80.txt'):
    if l[0]!='#': sc+= [float(x) for x in l.split()]
sc=np.array(sc); sc=sc[(sc>.5)&(sc<2)]
sil=set(); known=set(); R=[]; bim=set()
L=open(D+'v4-window-night-rows.txt').read().split('\n')
for l in L:
    p=[x.strip() for x in l.split('|')]
    if p[0]=='combo' and 'known findings only' in l: known.add(tuple(p[1:4]))
    if p[0]=='combo' and 'known silent:' in l:
        for z in l.split('known silent:')[1].split('|')[0].split(','):
            w=z.replace('(any event)','').split()
            if w: sil.add(tuple(p[1:4])+((' '.join(w[1:-1])),))
    if p[0]=='BIMODAL': bim.add(p[1].split(':')[0].strip())
nk=0; WD={}
for l in L:
    p=[x.strip() for x in l.split('|')]
    if p[0]=='X0':
        for e,r,w in re.findall(r'(\S[^=|@]*?)=(-?[\d.]+)@(-?[\d.]+)','|'.join(p[4:])): WD[tuple(p[1:4])+(e.strip(' ,;|'),)]=float(w)
for l in L:
    p=[x.strip() for x in l.split('|')]
    if p[0]!='copies' or len(p)<7: continue
    if ' / '.join(p[1:5]) in bim: continue
    try: b=float(p[5].split()[1]); v=np.array([float(x) for x in p[6].split()])/b
    except Exception: continue
    k=tuple(p[1:4]) in known or tuple(p[1:5]) in sil; nk+=k
    R.append((p[1:5],v,k))
# spread and shape
big=[np.log(np.maximum(v,.05)) for _,v,_ in R if len(v)>=15 and np.median(v)>0]
sd=np.array([x.std(ddof=1) for x in big]); S0=np.median(sd)
shape=np.concatenate([(x-np.median(x))/x.std(ddof=1) for x in big if len(x)>=40])
print('rows',len(R),'of them known',nk,'| big',len(big),'sd of log: 10/50/90 %%: %s'%np.round(np.quantile(sd,[.1,.5,.9]),3),'| bound scatter sd %.4f'%sc.std(),'| pairs',len({(r[0][1],r[0][2],r[0][3]) for r in R}))
lm=np.array([np.median(np.log(np.maximum(v,.05))) for _,v,_ in R]); n=np.array([len(v) for _,v,_ in R])
rs=np.array([np.log(np.maximum(v,.05)).std(ddof=1) for _,v,_ in R])
s=np.sqrt((8*S0**2+(n-1)*rs**2)/(8+n-1))         # spread shrunk with 8 df
key=[(r[0][1],r[0][2],r[0][3]) for r in R]; ks={k:i for i,k in enumerate(dict.fromkeys(key))}; g=np.array([ks[k] for k in key])
kn=np.array([r[2] for r in R]); nosteady=np.array([(r[0][3]=='flip') or (FL and r[0][3]=='limiter' and 'flat-plane' in r[0][1]) for r in R])
print('no steady by my reading:',nosteady.sum())
def bnd(m,size):
    if m=='wide': return 1+1.65*(rng.choice(sc,size)-1)
    if m=='none': return np.ones(size)
    return rng.choice(sc,size)
def q(a,i): return np.partition(a,i,axis=1)[:,i]
def med(a):
    a=np.sort(a,axis=1); m=a.shape[1]; return .5*(a[:,(m-1)//2]+a[:,m//2])
def run(W,mode,listFrom=.97,incl_known=False,hold=True,conf=True,ns='steady',raw=False):
    use0=np.where((incl_known|~kn)&(np.exp(lm)>.70))[0]
    if W is None: W=np.array([WD.get(tuple(R[i][0]),.02) for i in use0])
    nights=0; cnt=Counter(); 
    use=np.where((incl_known|~kn)&(np.exp(lm)>.70))[0]
    N=len(use); tops=Counter(); H=[]
    for t in range(T):
        if not raw:
            mu=lm[use]+rng.normal(size=N)*1.25*s[use]/np.sqrt(n[use])
            draw=lambda k: np.exp(mu[:,None]+s[use][:,None]*rng.choice(shape,(N,k)))
        else:
            draw=lambda k: np.array([rng.choice(R[i][1],k) for i in use])
        G=len(ks)
        fA=1+(bnd(mode,G)[g[use]]-1)/2; fB=bnd(mode,G)[g[use]]; fC=1+(bnd(mode,G)[g[use]]-1)/2
        if ns=='v2':
            z=nosteady[use]; e=lambda m: 1+2*(bnd(m,G)[g[use]]-1)
            fB=np.where(z,e(mode),fB); fA=np.where(z,e(mode),fA); fC=np.where(z,fB,fC)
        A=draw(80); B=draw(40); F=draw(40)
        nsd=nosteady[use] if ns=='open' else np.zeros(N,bool)
        held=(med(A)/fA>=listFrom)&~nsd if hold else np.zeros(N,bool)
        l27=q(A[:,:40],26)
        P=np.concatenate([B,F],1); p31=q(P,30)
        redH=held&(q(B,13)>l27)
        if conf: redH&=p31>l27
        r=B/fB[:,None]; click=(r[:,0]>1)|((r[:,0]>.8)&(r[:,:5].max(1)>1)); m5=med(r[:,:5])
        lo15,hi15=q(r[:,:15],3),q(r[:,:15],11); lo40=q(r,13)
        red=click&(m5>.85)&((lo15>1+W)|(~(hi15<1)&(lo40>1+W)))
        redU=red&~held
        if conf: redU&=(nsd|(p31/fC>1+W))
        redU&=~kn[use]
        cnt['held']+=redH.sum(); cnt['steady']+=(redU&~nsd).sum(); cnt['nosteady']+=(redU&nsd).sum(); H.append(held.sum())
        a=redH|redU; nights+=a.any()
        for i in np.where(a)[0]: tops[' / '.join(R[use[i]][0])]+=1
    p=100*nights/T
    return '%5.2f %% +- %.2f | a night: held %.4f, unheld %.4f, no steady %.4f | rows held %.0f | %s'%(p,100*(p/100*(1-p/100)/T)**.5,cnt['held']/T,cnt['steady']/T,cnt['nosteady']/T,np.mean(H),tops.most_common(2))
print('widths found for',sum(tuple(r[0]) in WD for r in R),'of',len(R),'| near rows wider than .02:',sum(WD.get(tuple(r[0]),.02)>.0201 and np.median(r[1])>.9 for r in R))
for m in ('boot','wide'):
    print(m,'as filed         ',run(None,m,ns='open'))
    print(m,'v2 factor        ',run(None,m,ns='v2',incl_known=True))
    print(m,'steady for all   ',run(None,m,incl_known=True))
