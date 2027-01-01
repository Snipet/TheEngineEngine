import json, sys, glob, os, math, collections
S="/tmp/claude-0/s/754125156528/scratchpad"; A=S+"/fin"; B=S+"/"+sys.argv[1]
rpm=lambda w: round(w*60/2/math.pi)
tot=collections.Counter(); byrow=collections.Counter(); out=[]
for f in sorted(glob.glob(A+"/content/builds/archetypes/*.json")):
    s=os.path.basename(f)[:-5]; a=json.load(open(f))["spec"]["ecu"].get("maps",{}); b=json.load(open(B+"/content/builds/archetypes/%s.json"%s))["spec"]["ecu"].get("maps",{})
    for t in ("knockLimit","camIn"):
        if not isinstance(a.get(t),dict) or not a[t].get("x"): continue
        ta,tb=a[t],b[t]; d=[(rpm(x),ta["y"][j],tb["z"][i][j]-ta["z"][i][j]) for i,x in enumerate(ta["x"]) for j in range(len(ta["y"]))]
        mv=[c for c in d if abs(c[2])>1e-9]; big=[c for c in mv if abs(c[2])>(1.0 if t=="knockLimit" else 0.1)]
        ax=" y-axis top %.3f->%.3f"%(ta["y"][-1],tb["y"][-1]) if ta["y"]!=tb["y"] else ""
        tot[t]+= bool(mv)
        for c in mv: byrow[(t,"1000" if c[0]==1000 else "above")]+=1
        out.append("%-28s %-10s moved %2d, most %5.2f%s%s"%(s,t,len(mv),max([abs(c[2]) for c in mv] or [0]),ax,("; over threshold: "+", ".join("%d/%.2f %+.1f"%c for c in big)) if big else ""))
print("\n".join(out)); print("tables with any move:",dict(tot)); print("cells moved by row:",dict(byrow))
