import random, sys, collections, statistics
random.seed(41)
f=sys.argv[1]
win=collections.defaultdict(dict); whole={}
for ln in open(f):
    p=[x.strip() for x in ln.split('|')]
    if ln.startswith('XBT |'): win[float(p[3])][int(p[1])]=float.fromhex(p[4])
    if ln.startswith('XBW |'): whole[int(p[1])]=float.fromhex(p[3])
def med(x):
    s=sorted(x); n=len(s); return 0.5*(s[(n-1)//2]+s[n//2])
idx=sorted(whole)
print('copies',len(idx))
for at in sorted(win):
    xs=[win[at][i] for i in idx]; b0=med(xs); w0=med([whole[i] for i in idx])
    first9=med(xs[:9])/b0
    out=[]
    for n in (9,20,40,80):
        d=[]; cw=[]
        for _ in range(4000):
            s=random.choices(idx,k=n)   # (with replacement for every n: a bootstrap of the bound at n copies)
            bt=med([win[at][i] for i in s])/b0; bw=med([whole[i] for i in s])/w0
            d.append(abs(bt-1)); cw.append((bt,bw))
        d.sort()
        r=statistics.correlation([a for a,_ in cw],[b for _,b in cw])
        out.append('n %2d: median %.1f%% 95th %.1f%% (corr with the whole run %.2f)'%(n,100*d[len(d)//2],100*d[int(.95*len(d))],r))
    print('flip at %.1f s: b0 %.3f; the night\'s own first 9 give %.3f of it'%(at,1.76*b0,first9)); print('   '+'\n   '.join(out))
