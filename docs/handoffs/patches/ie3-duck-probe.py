# IE-3's reading of ZzDuckTests' recordings: the tick and the thump of each, times the louder idle's own, under a duck of (down, silent, up) s
import sys,numpy as np,glob,os
D=sys.argv[1]+'/'; sr=48000; P=188*256
def corner(a,o): return float(np.abs(a[2*o:]-2*a[o:-o]+a[:-2*o]).max())
W=int(2.5*sr)
data={}
for f in sorted(glob.glob(D+'*.f32')):
    a=np.fromfile(f,'<f4').reshape(-1,2).astype(float); data[os.path.basename(f)[:-4]]=a
def sm(x): x=np.clip(x,0,1); return x*x*(3-2*x)
def env(n,dn,hold,up):
    t=(np.arange(n)-P)/sr
    if dn is None: return np.ones(n)
    return np.where(t<0, 1-sm((t+dn)/dn), sm((t-hold)/up))
ref={}
for k,a in data.items():
    old=a[P-int(.7*sr):P]; new=a[-int(1.0*sr):]
    ref[k]=[max(corner(old,o),corner(new,o)) for o in (1,48)]+[max(np.abs(old).max(),np.abs(new).max())]
for kind in ('pick','open'):
    for e in [(None,0,0),(.05,.1,.1),(.05,.2,.2),(.05,.3,.2),(.05,.4,.3),(.05,.6,.4),(.05,.8,.4),(.05,1.,.4)]:
        R=[]
        for k,a in data.items():
            if not k.startswith(kind) or k.startswith('open36'): continue
            s=P+int(e[1]*sr); b=(a*env(len(a),*e)[:,None])
            # the way down with the 0.35 s before it, then one second from where the sound comes back
            t=[];
            for q in(1,48):
                o=max(corner(a[P-int(.7*sr):P],q),corner(a[-sr:],q)); t.append(max(corner(b[P-int(.4*sr):P],q),corner(b[s:s+sr],q))/o)
            R.append((t[0],t[1],k))
        print(kind,e,'tick %.2f %s  thump %.2f %s  over 1.0: %d, over 1.36: %d of %d'%(max(R)[0],max(R)[2],max(R,key=lambda r:r[1])[1],max(R,key=lambda r:r[1])[2],sum(max(r[:2])>1 for r in R),sum(max(r[:2])>1.36 for r in R),len(R)))
