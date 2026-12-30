# usage: case.sh <label> ; runs in the ig tree with whatever cams.py/generate.py it has
set -u
S=/tmp/claude-0/s/754125156528/scratchpad; cd $S/ig; L=$S/w/case-$1; mkdir -p $L
B=build-dev/bin; F=content/builds/archetypes/economy-four-15.json
export TEE_BIN=$PWD/$B TEE_SIM=$PWD/sim TEE_SCHEMA=$PWD/$B/tee-schema
restore() { git checkout -q -- content/builds/archetypes/data content/builds/first.json content/builds/parts $(git ls-files content/builds/archetypes | grep '\.json$'); }
state() { python3 - "$1" <<'PY'
import json,sys
m=json.load(open(sys.argv[1]))["spec"]["ecu"]["maps"]
print("   file:", {k:(("table %dx%d"%(len(v["x"]),len(v["y"])) if v.get("x") else "EMPTY") if k=="camIn" else v) for k,v in m.items() if k.startswith("camIn")})
PY
}
sed -i '385s/idle=750/idle=250/' content/builds/archetypes/generate.py; grep -c "idle=250" content/builds/archetypes/generate.py
python3 content/builds/archetypes/generate.py --no-check > $L/gen1.log 2>&1
python3 content/builds/archetypes/cams.py --bin $B --sim sim --tmp $L/tmp economy-four-15 > $L/cams.log 2>&1; echo "== $1: cams.py:"; cut -c1-400 $L/cams.log
python3 content/builds/archetypes/generate.py --no-check > $L/gen2.log 2>&1
echo "== (1) the file that would ship, idle asked 250:"; state $F; $B/tee-dyno --cam-state --build $F --sim sim; cp $F $L/shipped-250.json
echo "   the application opens it:"; $B/tee-dyno --bake-calibration --build $L/shipped-250.json --sim sim --save $L/app-250.json > $L/app250.log 2>&1; echo "   rc=$?"; grep -i "baking\|idle\|cam\|spark\|saved\|nothing\|current" $L/app250.log | head -8
sed -i '385s/idle=250/idle=750/' content/builds/archetypes/generate.py
python3 content/builds/archetypes/generate.py --no-check > $L/gen3.log 2>&1
echo "== (2) the same refused build, its idle set back to 750 (where it holds):"; state $F; $B/tee-dyno --cam-state --build $F --sim sim; cp $F $L/idle-750.json
echo "   the application opens it (tee-dyno --bake-calibration):"
$B/tee-dyno --bake-calibration --build $L/idle-750.json --sim sim --save $L/after-app.json > $L/app.log 2>&1; echo "   rc=$?"; grep -i "baking\|idle\|cam\|spark\|saved\|nothing" $L/app.log | head -12
[ -f $L/after-app.json ] && { state $L/after-app.json; $B/tee-dyno --cam-state --build $L/after-app.json --sim sim; }
restore
