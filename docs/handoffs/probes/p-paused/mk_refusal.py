import sys
R=sys.argv[1]
p=R+"/content/builds/archetypes/cams.py"; s=open(p).read()
s=s.replace('''OWNED = ("camIn", "camInKey", "knockLimit", "knockLimitKey")''','''OWNED = ("camIn", "camInKey", "knockLimit", "knockLimitKey")
# the cam stage's verdict (C's idle gate, docs/handoffs/c-idle-verdict.md): a map the idle gate refused is saved with
# camInAuto on, camInRefused 1 and the verdict's key camInIdleKey beside camInKey, the candidate kept in camIn; all of
# it carried through, and Auto never turned off over a refusal
VERDICT = ("camInAuto", "camInRefused", "camInIdleKey")


def table(v):
    """A table by its content: axes and cells, none empty (a saved build carries an empty default as
    {"x": [], "y": [], "z": []}, which is no map)."""
    return isinstance(v, dict) and all(isinstance(v.get(k), list) and len(v[k]) > 0 for k in ("x", "y", "z"))''',1)
a='''    for k in OWNED:
        maps.pop(k, None)
    maps["camInAuto"] = True'''
assert a in s; s=s.replace(a,'''    for k in OWNED + VERDICT:
        maps.pop(k, None)
    maps["camInAuto"] = True''')
a='''        log.append("cam: " + ("baked" if os.path.exists(c) else "KEPT THE FORMULA") + (" (%s)" % idle[0] if idle else ""))'''
assert a in s; s=s.replace(a,'''        refused = os.path.exists(c) and json.load(open(c))["spec"]["ecu"].get("maps", {}).get("camInRefused", 0) == 1
        log.append("cam: " + ("KEPT THE FORMULA (refused by the idle gate)" if refused else "baked" if os.path.exists(c)
                              else "KEPT THE FORMULA") + (" (%s)" % idle[0] if idle else ""))''')
i=s.index('    whole = json.load(open(last))\n'); j=s.index('    return kept, log\n')
fn='''def keep(whole, diesel):
    """What a bake's last saved build gives the shipped files: the owned maps with their keys, the cam's verdict, the
    knock table's still-knocking cells; nothing a diesel does not bake."""
    saved = whole["spec"]["ecu"].get("maps", {})
    kept = {k: saved[k] for k in OWNED if k in saved and saved[k] not in (None, 0)
            and (k not in ("camIn", "knockLimit") or table(saved[k]))}
    # the cam's verdict, with the very map and key it was given for: a refusal keeps Auto on (the formula plays)
    if "camIn" in kept and "camInKey" in kept:
        if saved.get("camInRefused", 0) == 1:
            kept["camInAuto"] = True
            kept["camInRefused"] = 1
        elif "camInRefused" in saved:
            kept["camInAuto"] = False
            kept["camInRefused"] = 0
        if "camInIdleKey" in saved:
            kept["camInIdleKey"] = saved["camInIdleKey"]
    # the knock table's cells that still knocked at the bake's most retard (FP's root field "stillKnocking",
    # docs/formats.md), kept only with the very table it names (its key the kept table's)
    sk = whole.get("stillKnocking")
    if isinstance(sk, dict) and "knockLimitKey" in kept and sk.get("key") == kept["knockLimitKey"]:
        kept["stillKnocking"] = sk
    # a cam map only with its key and a table (an unphased build's saved file carries the empty default); no spark
    # table on a diesel (C's be3ce9c4: the app reads a compression-ignition build as current for it, nothing to bake)
    if "camInKey" not in kept or "camIn" not in kept:
        for k in ("camIn", "camInKey") + VERDICT:
            kept.pop(k, None)
    if diesel or "knockLimit" not in kept:
        kept.pop("knockLimit", None)
        kept.pop("knockLimitKey", None)
        kept.pop("stillKnocking", None)
    return kept


'''
s=s[:i]+'    kept = keep(json.load(open(last)), b["spec"]["fuel"].get("kind") == "Diesel")\n'+s[j:]
k=s.index('def bake('); s=s[:k]+fn+s[k:]
open(p,"w").write(s)
p=R+"/content/builds/archetypes/generate.py"; s=open(p).read()
a='''        if "camIn" in m:
            t["maps.camInAuto"] = False
            t["maps.camIn"] = m["camIn"]
            if "camInKey" in m:
                t["maps.camInKey"] = m["camInKey"]
'''
assert a in s; s=s.replace(a,'''        if "camIn" in m:
            # a map the idle gate refused (camInRefused 1) ships as its candidate with Auto on: the formula plays, and
            # the app reads the verdict current for these fields (C's idle gate); a kept map with Auto off
            refused = m.get("camInRefused", 0) == 1
            t["maps.camInAuto"] = refused
            t["maps.camIn"] = m["camIn"]
            if "camInKey" in m:
                t["maps.camInKey"] = m["camInKey"]
            for k in ("camInRefused", "camInIdleKey"):
                if k in m:
                    t["maps." + k] = m[k]
''')
a='''    if "camIn" in baked:
        notes += " Its intake cam map is baked (the cam swept at full load, the best advance by speed: cams.py)."'''
assert a in s; s=s.replace(a,'''    if "camIn" in baked and baked.get("camInRefused", 0) == 1:
        notes += (" Its intake cam plays the formula: the map baked for it (the cam swept at full load) was refused by "
                  "the idle gate, and the refusal is kept with its key (cams.py).")
    elif "camIn" in baked:
        notes += " Its intake cam map is baked (the cam swept at full load, the best advance by speed: cams.py)."''')
open(p,"w").write(s)
