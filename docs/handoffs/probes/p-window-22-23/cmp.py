import json, sys, glob, os, math
S="/tmp/claude-0/s/754125156528/scratchpad"; A=S+"/fin"; B=S+"/"+sys.argv[1]
def strip(o):
    if isinstance(o,dict): return {k:strip(v) for k,v in o.items() if k not in("knockLimitKey","camInKey")}
    if isinstance(o,list): return [strip(v) for v in o]
    return o
files=[f[len(A)+1:] for f in glob.glob(A+"/content/builds/**/*.json",recursive=True)]
moved=[]
for f in sorted(files):
    if not os.path.exists(B+"/"+f): continue
    a=json.load(open(A+"/"+f)); b=json.load(open(B+"/"+f))
    if strip(a)!=strip(b): moved.append(f)
print("files compared %d; files whose values differ (keys dropped): %d"%(len(files),len(moved)))
rpm=lambda w: round(w*60/2/math.pi)
for f in moved:
    if "/archetypes/" not in f or "/data/" in f: continue
    a=json.load(open(A+"/"+f))["spec"]["ecu"].get("maps",{}); b=json.load(open(B+"/"+f))["spec"]["ecu"].get("maps",{})
    for t in ("knockLimit","camIn"):
        if a.get(t)==b.get(t) or not isinstance(a.get(t),dict): continue
        ta,tb=a[t],b[t]; cells=[]
        for i,x in enumerate(ta["x"]):
            for j,y in enumerate(ta["y"]):
                d=tb["z"][i][j]-ta["z"][i][j]
                if abs(d)>0: cells.append("%d rpm/%.2f %+.2f"%(rpm(x),y,d))
        ax=[k for k in("x","y") if ta[k]!=tb[k]]
        print("  %s %s: %d cells move%s: %s"%(os.path.basename(f)[:-5],t,len(cells)," (axes "+",".join(ax)+" moved)" if ax else "","; ".join(cells[:12])+(" ..." if len(cells)>12 else "")))
