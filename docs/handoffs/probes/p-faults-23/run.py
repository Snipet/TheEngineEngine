import json, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
T = "/tmp/claude-0/s/754125156528/scratchpad/fx"; O = "/tmp/claude-0/s/754125156528/scratchpad/w/faults"
BIN = T + "/build-dev/bin/tee-dyno"; SIM = T + "/sim"
OWNED = ("camIn", "camInKey", "knockLimit", "knockLimitKey")
def dyno(args, out):
    r = subprocess.run([BIN] + args + ["--sim", SIM], capture_output=True, text=True, cwd=T)
    open(out, "w").write(r.stdout + "\n--stderr--\n" + r.stderr)
def one(slug):
    b = json.load(open(f"{T}/content/builds/archetypes/{slug}.json"))
    m = b["spec"]["ecu"].setdefault("maps", {})
    for k in OWNED: m.pop(k, None)
    m["camInAuto"] = True; m["knockLimitAuto"] = True; b.pop("stillKnocking", None)
    src = f"{O}/{slug}.in.json"; json.dump(b, open(src, "w"))
    s1 = f"{O}/{slug}.spark1.json"
    dyno(["--bake-spark", "--build", src, "--save", s1], f"{O}/{slug}.spark1.txt")
    last = s1 if os.path.exists(s1) else src
    if b["spec"]["valve"].get("inPhaseRange"):
        c = f"{O}/{slug}.cam.json"
        dyno(["--bake-cam", "--build", last, "--save", c], f"{O}/{slug}.cam.txt")
        if os.path.exists(c) and os.path.exists(s1):
            cb = json.load(open(c)); cm = cb["spec"]["ecu"].setdefault("maps", {})
            for k in ("knockLimit", "knockLimitKey"): cm.pop(k, None)
            cm["knockLimitAuto"] = True; cb.pop("stillKnocking", None)
            c0 = f"{O}/{slug}.cam-nospark.json"; json.dump(cb, open(c0, "w"))
            dyno(["--bake-spark", "--build", c0, "--save", f"{O}/{slug}.spark2.json"], f"{O}/{slug}.spark2.txt")
    return slug
slugs = sorted(f[:-5] for f in os.listdir(T + "/content/builds/archetypes") if f.endswith(".json"))
print(len(slugs), flush=True)
with ThreadPoolExecutor(3) as ex:
    for s in ex.map(one, slugs): print("done", s, flush=True)
