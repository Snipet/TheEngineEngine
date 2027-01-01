import json, sys, glob, os, math
S="/tmp/claude-0/s/754125156528/scratchpad"; A=S+"/fin"; B=S+"/"+sys.argv[1]; C=S+"/w/bake/copies"
copies=sorted(d for d in os.listdir(C) if os.path.isdir(os.path.join(C,d)))
rpm=lambda w: round(w*60/2/math.pi)
n=out=0; outs=[]
for f in sorted(glob.glob(A+"/content/builds/archetypes/*.json")):
    s=os.path.basename(f)[:-5]; a=json.load(open(f))["spec"]["ecu"].get("maps",{}); b=json.load(open(B+"/content/builds/archetypes/%s.json"%s))["spec"]["ecu"].get("maps",{})
    for t,tol in (("knockLimit",0.05),("camIn",0.01)):
        if not isinstance(a.get(t),dict) or not a[t].get("x"): continue
        cps=[json.load(open(os.path.join(C,c,s,"kept.json")))[t] for c in copies]
        for i,x in enumerate(a[t]["x"]):
            for j,y in enumerate(a[t]["y"]):
                v=b[t]["z"][i][j]; base=a[t]["z"][i][j]
                if abs(v-base)<=1e-9: continue
                n+=1; r=[base]+[c["z"][i][j] for c in cps]
                if v<min(r)-tol or v>max(r)+tol:
                    out+=1; d=min(abs(v-min(r)),abs(v-max(r)))
                    if d>(0.5 if t=="knockLimit" else 0.1): outs.append("%s %s %d/%.2f: %.1f outside %.1f..%.1f"%(s,t,rpm(x),y,v,min(r),max(r)))
print("cells that move on the %s: %d; outside the twenty's eight readings: %d; of those by more than 0.5 deg (knock) or any step (cam): %d"%(sys.argv[1],n,out,len(outs)))
print("\n".join(outs))
