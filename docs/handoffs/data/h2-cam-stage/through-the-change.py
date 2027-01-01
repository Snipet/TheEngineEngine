# as tc.py, candidates SIM:build:content against C0 on first.json, pedals too
import sys; sys.argv=[sys.argv[0]]+sys.argv[1:]
import subprocess,os,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; V=[a.split(':') for a in sys.argv[2:]]; P=[float(x) for x in sys.argv[1].split(',')]
def ramp(a,b,secs):
    n=int(secs/0.02); return ''.join(f'dyno={a+(b-a)*k/n:.0f};run=0.02;' for k in range(1,n+1))
R=[('up250',2500,3500,4),('up1000',2500,3500,1),('down250',3500,2500,4),('down1000',3500,2500,1)]
def one(j):
    p,(n,a,b,t),h,i=j; f,B,C=V[i]; o=f'{S}/th/t2-{p}-{n}-{h}-{i}-{f}'
    e=dict(os.environ,PROBE_FILE=B,PROBE_CONTENT=C,PROBE_SIM=f'{S}/k-{f}',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;crank.rpm',PROBE_SEQ=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr={p};dyno={a};run={h};fine=15;{ramp(a,b,t)}run=1')
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True)
    L=[[float(x) for x in l.split()] for l in open(o)]; L=[q for q in L if q[0]>3.6+h+0.05]
    i=next(i for i in range(1,len(L)) if L[i][8]!=L[i-1][8]); t0=L[i][0]; w=[q[10] for q in L if abs(q[0]-t0)<.5]; w2=[q[10] for q in L if 0<=q[0]-t0<.3]
    return j,(sum(w)/len(w),sum(w2)/len(w2),L[i][7])
H=(5,5.13,5.31); J=[(p,r,h,i) for p in P for r in R for h in H for i in range(len(V))]; D={}
with c.ThreadPoolExecutor(4) as x:
    for j,v in x.map(one,J): D[j]=v
for p in P:
    for r in R:
        m=[[sum(D[p,r,h,i][k] for h in H)/3 for k in range(3)] for i in range(len(V))]
        print(p,r[0],f'{m[0][0]:.1f}',*[f'| {V[i][0]} {V[i][1][:12]} {100*(m[i][0]/m[0][0]-1):+.2f} % (0.3 s after {100*(m[i][1]/m[0][1]-1):+.1f} %, phase then {m[i][2]:.0f})' for i in range(1,len(V))],flush=True)
