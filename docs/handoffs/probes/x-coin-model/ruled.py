import random, sys, math, pickle
src=open('win/mech2.py').read().split("print('row-events")[0]
sys.argv=['x','proof/last-v4-021613.log','1']; exec(src)
def q(s,i): return sorted(s)[i]
def run(W,mode,T,seed):
    random.seed(seed); nights=0; held_r=0; unheld_r=0
    for t in range(T):
        n=0
        for nm,v in rows:
            # the list night: 80 copies (first 40 the night's own seeds), the steady bound
            fA=1+(fdraw(mode)-1)/2
            xA=random.choices(v,k=80)          # excess in units of the row's own printed bound (bound-free in excess)
            m40=med(xA[:40])/fA
            held = m40>=0.97
            listed27=q(xA[:40],26)
            # the test night
            fB=fdraw(mode); base=random.choices(v,k=40)
            if held:
                # held rows always to 40 copies; red if tonight's 14th of 40 over the listed 27th (excess units)
                if q(base,13)>listed27:
                    fresh=random.choices(v,k=40); pool=base+fresh
                    if q(pool,30)>listed27: n+=1; held_r+=1
                continue
            vB,cB=judge([x/fB for x in base],W)
            if vB!='red': continue
            fC=1+(fdraw(mode)-1)/2
            fresh=random.choices(v,k=40); pool=[x/fC for x in base+fresh]
            if q(pool,30)>1+W: n+=1; unheld_r+=1
        nights+=n>0
    return 100*nights/T, held_r/T, unheld_r/T
for W in (0.02,0.065):
    print('width',W,' | '.join('%s: %.1f%% (held %.3f, unheld %.3f a night)'%((m,)+run(W,m,400,hash(m)%1000)) for m in ('boot','wide','t4')))
