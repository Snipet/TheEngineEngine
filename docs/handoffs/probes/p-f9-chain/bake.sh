set -u
S=/tmp/claude-0/s/754125156528/scratchpad; cd $S/wf9; L=$S/w/f9
export TEE_BIN=$S/fx/build-dev/bin TEE_SIM=$PWD/sim TEE_SCHEMA=$S/fx/build-dev/bin/tee-schema
echo "start $(date -u +%T) sim $(git write-tree --prefix=sim/)"
python3 content/builds/archetypes/generate.py > $L/gen1.log 2>&1; echo "gen1 rc=$? $(date -u +%T) | $(grep 'idle check' $L/gen1.log)"
T0=$(date +%s); python3 content/builds/archetypes/cams.py --bin $TEE_BIN --sim sim --jobs 4 --tmp $L/tmp > $L/cams.log 2>&1; echo "cams rc=$? kept formula $(grep -c 'KEPT THE FORMULA' $L/cams.log) $(( $(date +%s)-T0 )) s $(date -u +%T)"
python3 content/builds/archetypes/generate.py > $L/gen2.log 2>&1; echo "gen2 rc=$? $(date -u +%T) | $(grep 'idle check' $L/gen2.log)"
echo "bake-maps.json sha256 $(sha256sum content/builds/archetypes/data/bake-maps.json | cut -d' ' -f1)"; git status --porcelain | grep -v '^??' | wc -l
