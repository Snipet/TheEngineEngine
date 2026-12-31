# the part-pedal judge: args base,cand,...  each SIM[:build:content]; held and climbing through the band
import subprocess,os,sys,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; H='/home/user/h2d/content'
V=[(a.split(':')+['first.json',H])[:3] if a.count(':')==0 else a.split(':') for a in sys.argv[1:]]
P=(0.2,0.3,0.4,0.6,1.0)
def ramp(a,b,r):
    n=max(1,int(abs(b-a)/r/0.02)); return ''.join(f'dyno={a+(b-a)*k/n:.1f};run=0.02;' for k in range(1,n+1))
def one(j):
    kind,p,a,b,r,vi=j; f,B,C=V[vi]; o=f'{S}/th/ju-{kind}-{p}-{a}-{b}-{r}-{vi}-{f}'
    q=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr={p};dyno={a};run=5;'
    q+= ramp(a,b,300)+'run=5;fine=15;run=2' if kind=='held' else 'fine=15;'+ramp(a,b,r)+'run=0.3'
    e=dict(os.environ,PROBE_FILE=B,PROBE_CONTENT=C,PROBE_SIM=f'{S}/k-{f}',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;ecu.one.loadAvg',PROBE_SEQ=q)
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True)
    L=[[float(x) for x in l.split()] for l in open(o)]; T=L[-1][0]
    L=[x for x in L if x[0]>T-2] if kind=='held' else [x for x in L if x[0]>8.65 and 2780<=x[1]<=3130]
    m=lambda i:sum(x[i] for x in L)/max(1,len(L))
    return j,(m(10),m(7),m(8),m(11))
J=[]
for p in P:
    for a,bs in ((2500,(2850,2950,3030)),(3500,(3080,2950,2870))):
        J+=[('held',p,a,b,0) for b in bs]
    J+=[('go',p,a,b,r) for a,b in ((2500,3400),(3400,2500)) for r in (100,400)]
D={}
with c.ThreadPoolExecutor(4) as x:
    for j,v in x.map(one,[j+(i,) for j in J for i in range(len(V))]): D[j]=v
print('pedal, point: base N m (lobe, phase, load) | each candidate: % (lobe, phase)')
for j in J:
    z=D[j+(0,)]; n=f'{j[1]} '+(f'held {j[3]} from {j[2]}' if j[0]=='held' else f'{"up" if j[3]>j[2] else "down"} at {j[4]}')
    print(f'{n:24}{z[0]:7.1f} ({z[2]:.1f}, {z[1]:.0f}, {z[3]:.2f}) |',' | '.join(f'{100*(v[0]/z[0]-1):+.1f}{" MISS" if v[0]<0.99*z[0] else ""} ({v[2]:.1f}, {v[1]:.0f})' for v in (D[j+(i,)] for i in range(1,len(V)))))
