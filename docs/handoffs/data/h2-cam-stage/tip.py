# floored from a held 0.2 pedal at the same speed: args SIM:build:content ... (the first is today)
import subprocess,os,sys,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; V=[a.split(':') for a in sys.argv[1:]]
def ramp(a,b):
    n=max(1,int(abs(b-a)/300/0.02)); return ''.join(f'dyno={a+(b-a)*k/n:.1f};run=0.02;' for k in range(1,n+1))
def one(j):
    a,b,h,i=j; f,B,C=V[i]; o=f'{S}/th/tip-{a}-{b}-{h}-{i}-{f}'; r=ramp(a,b); n=r.count('run'); t0=3.6+5+n*.02+h+.05
    e=dict(os.environ,PROBE_FILE=B,PROBE_CONTENT=C,PROBE_SIM=f'{S}/k-{f}',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;intk.pPlenum',PROBE_SEQ=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr=0.2;dyno={a};run=5;{r}run={h};fine=5;run=0.05;thr=1;run=9')
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True)
    L=[[float(x) for x in l.split()] for l in open(o)]; L=[x for x in L if x[0]>L[-1][0]-9.04]; z=L[-1][0]-9.0
    g=lambda t,k,w=.04:(lambda q:sum(q)/len(q))([x[k] for x in L if abs(x[0]-z-t)<=w])
    end=g(8.8,11,.15); t9=next(x[0]-z for x in L if x[11]>=.9*end)
    return j,[g(.5,10),g(1,10),g(2,10),t9,g(0,11)/1000,g(0,8)]
H=(5,5.31); J=[(a,b,h,i) for a,b in ((2500,2850),(2500,2950),(2500,3030),(3500,2870),(3500,2950),(3500,3080)) for h in H for i in range(len(V))]
D={}
with c.ThreadPoolExecutor(4) as x:
    for j,v in x.map(one,J): D[j]=v
for a,b in ((2500,2850),(2500,2950),(2500,3030),(3500,2870),(3500,2950),(3500,3080)):
    m=[[sum(D[a,b,h,i][k] for h in H)/len(H) for k in range(6)] for i in range(len(V))]
    print(f'{b} from {a}, lobe {m[0][5]:.0f}: today N m at 0.5, 1, 2 s {m[0][0]:.0f} {m[0][1]:.0f} {m[0][2]:.0f}, 90 % of the floored manifold in {m[0][3]:.2f} s, from {m[0][4]:.0f} kPa',*[f'| {V[i][1]}: '+' '.join(f'{100*(m[i][k]/m[0][k]-1):+.1f}%' for k in (0,1,2))+f', {m[i][3]:.2f} s ({100*(m[i][3]/m[0][3]-1):+.1f}%), from {m[i][4]:.0f}' for i in range(1,len(V))],flush=True)
