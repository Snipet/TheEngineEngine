import subprocess,os,concurrent.futures as c
S='/tmp/claude-0/s/870228048592/scratchpad'; A=('first.json','/home/user/h2d/content'); H=('first-h1.json',S+'/pc/content')
def run(o,f,b,q,x):
    e=dict(os.environ,PROBE_FILE=b[0],PROBE_CONTENT=b[1],PROBE_SIM=f'{S}/k-{f}',PROBE_FRESH='1',PROBE_BLIP=o,PROBE_FIELDS='vt.lab.phIn.phase;vt.lab.stageWant;ecu.one.camIn;tel.engine.torque;ecu.one.boost',PROBE_SEQ=q)
    subprocess.run([S+'/bin/probe-new','[.h2idle]'],env=e,cwd='/home/user/h2',capture_output=True); return [[float(x) for x in l.split()] for l in open(o)]
def bf(j):
    p,lo,hi,(f,b)=j; q=''.join(f'dyno={hi};run=0.3;dyno={lo};run=0.3;' for _ in range(20))
    L=[x for x in run(f'{S}/th/b2-{p}-{lo}-{hi}-{f}-{b[0]}',f,b,f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr={p};dyno=2600;run=5;dyno={lo};run=2;fine=1;{q}run=0.1',0) if x[0]>10.7]; P=[x[7] for x in L]
    return f'pedal {p}, {lo}-{hi} every 0.3 s, {f} {b[0]}: lobe changes {sum(a[8]!=b[8] for a,b in zip(L,L[1:]))}, asked turned {sum(abs(a[9]-b[9])>8 for a,b in zip(L,L[1:]))}, phaser {min(P):.0f}..{max(P):.0f} travelled {sum(abs(a-b) for a,b in zip(P,P[1:])):.0f}, mean {sum(x[10] for x in L)/len(L):.1f}'
def sp(j):
    p,kind,(f,b)=j
    ramp=''.join(f'dyno={2400+900*k/450:.1f};run=0.02;' for k in range(1,451)) if kind=='climb' else ''
    q=f'run=0.1;ign=2;run=1.5;ign=1;run=2;mode=2;thr=0;dyno={2400 if kind=="climb" else kind};run=6;fine=15;thr={p};'+(ramp+'run=3' if ramp else 'run=12')
    L=run(f'{S}/th/sp-{p}-{kind}-{f}-{b[0]}',f,b,q,0); t0=9.65
    g=lambda t,i:(lambda w:sum(w)/len(w))([x[i] for x in L if t0+t-.15<x[0]<t0+t+.15])
    return (p,kind),[g(3,11)/1000,g(10,11)/1000,g(3,10),g(10,10)]
V=[('C0',A),('CM',H)]
with c.ThreadPoolExecutor(4) as x:
    for r in x.map(bf,[(p,lo,hi,v) for p in (1,.4) for lo,hi in ((2950,3030),(2750,3150)) for v in V]): print(r,flush=True)
    J=[(p,k,v) for p in (.2,.3,.4) for k in ('climb',2600,2850,2950,3030) for v in V]; R=list(x.map(sp,J))
    for a,b in zip(R[::2],R[1::2]): print(a[0],'boost kPa 3 s, 10 s; N m: today',[round(q,1) for q in a[1]],'rule+rows',[round(q,1) for q in b[1]],['%+.1f%%'%(100*(q/w-1)) for q,w in zip(b[1],a[1])],flush=True)
