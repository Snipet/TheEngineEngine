import json,subprocess,os,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; C=S+'/pc/content'
b=json.load(open(C+'/builds/first.json')); D=(0,10,20,30,40,50,60)
for d in D:
    b['spec']['ecu']['maps']['camIn']['z']=[[float(d)]*4 for _ in range(10)]; json.dump(b,open(f'{C}/builds/first-p{d}.json','w'))
def ramp(a,b,r):
    n=int(abs(b-a)/r/0.02); return ''.join(f'dyno={a+(b-a)*k/n:.1f};run=0.02;' for k in range(1,n+1))
def one(j):
    p,a,w,d=j; o=f'{S}/th/wa-{p}-{a}-{w}-{d}'
    e=dict(os.environ,PROBE_FILE=f'first-p{d}.json',PROBE_CONTENT=C,PROBE_SIM=S+'/k-G3',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;ecu.one.loadAvg',PROBE_SEQ=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr={p};dyno={a};run=4;{ramp(a,w,300)}run=4;fine=15;run=2')
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True)
    L=[[float(x) for x in l.split()] for l in open(o)]; T=L[-1][0]; L=[x for x in L if x[0]>T-2]; m=lambda i:sum(x[i] for x in L)/len(L)
    return j,(m(10),m(8),m(11))
J=[(p,a,w,d) for p in (.2,.3,.4,.6,1.) for a,w in ((2500,2800),(2500,3000),(3500,3080),(3500,2950)) for d in D]; R={}
with c.ThreadPoolExecutor(4) as x:
    for j,v in x.map(one,J): R[j]=v
for p in (.2,.3,.4,.6,1.):
    for a,w in ((2500,2800),(2500,3000),(3500,3080),(3500,2950)):
        v=[R[p,a,w,d] for d in D]; k=max(range(7),key=lambda i:v[i][0])
        print(p,w,'small' if a<w else 'big',f'load {min(x[2] for x in v):.2f}-{max(x[2] for x in v):.2f} lobes {sorted(set(round(x[1],1) for x in v))} best {D[k]}:',*[f'{x[0]:.0f}' for x in v],flush=True)
