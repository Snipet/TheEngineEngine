import csv, json, os, statistics, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
S = "/tmp/claude-0/s/754125156528/scratchpad"; RPM = 2 * 3.141592653589793 / 60
TOOL = S + "/fx/build-dev/bin/tee-render"; SCEN = S + "/w23/content/validation/scenarios"
SRC = S + "/w23/content/builds/archetypes"   # the 23's baked builds, the same for both sims
tag, sim = sys.argv[1], sys.argv[2]; OUT = S + "/w/f9/gate/" + tag; os.makedirs(OUT, exist_ok=True)
def one(slug):
    path = os.path.join(SRC, slug + ".json"); doc = json.load(open(path))
    asked = doc["spec"]["ecu"]["idle"]["speed"] / RPM; row = [slug, "%.0f" % asked]
    for name, t0, t1 in (("p-idle-warm", 8.0, 14.0), ("p-cold-start", 8.0, 11.5)):
        out = os.path.join(OUT, slug + "-" + name)
        subprocess.run([TOOL, "--build", path, "--scenario", os.path.join(SCEN, name + ".json"), "--out", out + ".wav",
                        "--tel", "engine.speed,engine.state", "--sim", sim], capture_output=True)
        rows = list(csv.DictReader(open(out + ".csv")))
        os.remove(out + ".wav") if os.path.exists(out + ".wav") else None
        w = [r for r in rows if t0 <= float(r["time"]) <= t1]; rpm = [float(r["engine.speed"]) / RPM for r in w]
        row += ["%.3f" % statistics.mean(rpm), "%.3f" % statistics.pstdev(rpm), "%d" % min(float(r["engine.state"]) for r in w)]
    return "\t".join(row)
slugs = sorted(f[:-5] for f in os.listdir(SRC) if f.endswith(".json"))
with ThreadPoolExecutor(2) as ex:
    open(OUT + ".tsv", "w").write("slug\tasked\twarm_mean\twarm_sd\twarm_state\tcold_mean\tcold_sd\tcold_state\n" + "\n".join(ex.map(one, slugs)) + "\n")
print(tag, "done")
