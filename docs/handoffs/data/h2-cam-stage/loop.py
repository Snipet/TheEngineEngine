# does a swing die or live: held 30 s on the small lobe; args SIM:build:content ...
import subprocess,os,sys,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; V=[a.split(':') for a in sys.argv[1:]]
def one(j):
    p,b,h,i=j; f,B,C=V[i]; o=f'{S}/th/lo-{p}-{b}-{h}-{i}-{f}'; n=int((b-2500)/300/.02); r=''.join(f'dyno={2500+(b-2500)*k/n:.1f};run=0.02;' for k in range(1,n+1))
    e=dict(os.environ,PROBE_FILE=B,PROBE_CONTENT=C,PROBE_SIM=f'{S}/k-{f}',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;ecu.one.loadAvg',PROBE_SEQ=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr={p};dyno=2500;run={h};{r}run=1;fine=6;run=30')
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True)
    L=[[float(x) for x in l.split()] for l in open(o)]; L=[x for x in L if x[0]>L[-1][0]-30]; dt=30/len(L); m=int(.1/dt)
    def slow(k):
        a=[x[k] for x in L]; s=[0]
        for v in a: s.append(s[-1]+v)
        return [(s[q+m]-s[q])/m for q in range(len(a)-m)]
    ld,ask=slow(11),slow(9); out=[]
    for t0 in (0,5,10,15,20,24.8):
        q=ld[int(t0/dt):int((t0+5)/dt)]; w=ask[int(t0/dt):int((t0+5)/dt)]; out.append((max(q)-min(q),max(w)-min(w)))
    raw=[x[11] for x in L if x[0]>L[-1][0]-5]; q=ld[int(15/dt)::max(1,int(.02/dt))]; mu=sum(q)/len(q); q=[v-mu for v in q]; e0=sum(v*v for v in q) or 1
    ac=[sum(a*b for a,b in zip(q,q[k:]))/e0 for k in range(5,300)]
    pk=max((ac[k],(k+5)*.02) for k in range(1,len(ac)-1) if ac[k]>=ac[k-1] and ac[k]>=ac[k+1]) if any(ac[k]>=ac[k-1] and ac[k]>=ac[k+1] for k in range(1,len(ac)-1)) else (0,0)
    return j,(out,max(raw)-min(raw),pk,sum(ld[-250:])/250,sum(ask[-250:])/250,sum(x[10] for x in L[-len(L)//6:])/(len(L)//6+1),sum(a[8]!=b[8] for a,b in zip(L,L[1:])))
J=[(p,b,h,i) for b in (3030,2900) for p in (.26,.28,.30) for h in (5,8) for i in range(len(V))]
with c.ThreadPoolExecutor(4) as x:
    for j,(o,raw,pk,ld,ask,tq,ch) in x.map(one,J): print(f'{j[1]} pedal {j[0]} after {j[2]} s, {V[j[3]][1][:8]}: swing of 0.1 s means, load (phase): '+', '.join(f'{a:.3f} ({b:.1f})' for a,b in o)+f'; ripple at the end {raw:.3f}; period {pk[1]:.2f} s at {pk[0]:.2f}; at {ld:.3f}, {ask:.0f} deg, {tq:.0f} N m, lobe changes {ch}',flush=True)
