import importlib.util, json, sys, copy
spec = importlib.util.spec_from_file_location("cams", sys.argv[1]); cams = importlib.util.module_from_spec(spec); spec.loader.exec_module(cams)
T = {"x": [1.0, 2.0], "y": [0.0, 3.0], "z": [[0.0, 5.0], [10.0, 15.0]]}; E = {"x": [], "y": [], "z": []}
def w(**m): return {"spec": {"ecu": {"maps": m}}}
cases = [
 ("today's kept map (no verdict fields)", w(camIn=T, camInKey=7, camInAuto=False, knockLimit=T, knockLimitKey=9, knockLimitAuto=False), False,
  {"camIn": T, "camInKey": 7, "knockLimit": T, "knockLimitKey": 9}),
 ("a refusal: candidate, Auto on, refused 1, both keys", w(camIn=T, camInKey=7, camInAuto=True, camInRefused=1, camInIdleKey=11, knockLimit=T, knockLimitKey=9), False,
  {"camIn": T, "camInKey": 7, "camInAuto": True, "camInRefused": 1, "camInIdleKey": 11, "knockLimit": T, "knockLimitKey": 9}),
 ("a kept map under the verdict: refused 0", w(camIn=T, camInKey=7, camInAuto=False, camInRefused=0, camInIdleKey=11), False,
  {"camIn": T, "camInKey": 7, "camInAuto": False, "camInRefused": 0, "camInIdleKey": 11}),
 ("an empty camIn with a key (VER's case): no map", w(camIn=E, camInKey=7, camInAuto=True, knockLimit=T, knockLimitKey=9), False,
  {"knockLimit": T, "knockLimitKey": 9}),
 ("an unphased build: empty default, no key", w(camIn=E, knockLimit=T, knockLimitKey=9), False, {"knockLimit": T, "knockLimitKey": 9}),
 ("an empty knock table with its key: no table", w(knockLimit=E, knockLimitKey=9), False, {}),
 ("a diesel", w(camIn=T, camInKey=7, knockLimit=T, knockLimitKey=9), True, {"camIn": T, "camInKey": 7}),
]
bad = 0
for name, whole, diesel, want in cases:
    got = cams.keep(copy.deepcopy(whole), diesel)
    ok = got == want; bad += not ok
    print(("ok  " if ok else "FAIL") + " " + name + ("" if ok else "\n     got %s" % json.dumps(got)))
sys.exit(1 if bad else 0)
