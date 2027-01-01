# held where the map is steep in load: the swing of the load read, the phase asked for and the phaser, 3 s: args SIM:build:content ...
import subprocess,os,sys,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; V=[a.split(':') for a in sys.argv[1:]]
def ramp(a,b):
    n=max(1,int(abs(b-a)/300/0.02)); return ''.join(f'dyno={a+(b-a)*k/n:.1f};run=0.02;' for k in range(1,n+1))
def one(j):
    p,a,b,i=j; f,B,C=V[i]; o=f'{S}/th/st-{p}-{a}-{b}-{i}-{f}'
    e=dict(os.environ,PROBE_FILE=B,PROBE_CONTENT=C,PROBE_SIM=f'{S}/k-{f}',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;ecu.one.loadAvg',PROBE_SEQ=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr={p};dyno={a};run=6;{ramp(a,b)}run=8;fine=1;run=3')
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True)
    L=[[float(x) for x in l.split()] for l in open(o)]; L=[x for x in L if x[0]>L[-1][0]-3]; w=lambda k:(min(x[k] for x in L),max(x[k] for x in L)); t=lambda k:sum(abs(q[k]-r[k]) for q,r in zip(L,L[1:]))/3
    return j,(w(11),w(9),w(7),t(9),t(7),sum(x[10] for x in L)/len(L))
J=[(p,a,b,i) for p in (.28,.3,.32,.34,.36,.4) for a,b in ((2500,2900),(2500,3030),(3500,2950)) for i in range(len(V))]; D={}
with c.ThreadPoolExecutor(4) as x:
    for j,v in x.map(one,J): D[j]=v
for p in (.28,.3,.32,.34,.36,.4):
    for a,b in ((2500,2900),(2500,3030),(3500,2950)):
        print(f'pedal {p} {b} from {a}',*[f'| {V[i][1][:8]} load {v[0][0]:.3f}-{v[0][1]:.3f} asked {v[1][0]:.1f}-{v[1][1]:.1f} phaser {v[2][0]:.1f}-{v[2][1]:.1f}, deg/s {v[3]:.0f} {v[4]:.0f}, {v[5]:.0f} N m' for i in range(len(V)) for v in [D[p,a,b,i]]],flush=True)
