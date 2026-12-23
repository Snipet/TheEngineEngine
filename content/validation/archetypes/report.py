#!/usr/bin/env python3
"""Card P's misses table: runs (or reads) tee-validate on every archetype and writes docs/manual/validation.md.

    python3 content/validation/archetypes/report.py [--bin build-dev/bin] [--from DIR] [--jobs 3]

--from DIR reads tee-validate's printed tables from DIR/<slug>.txt instead of running it (each run takes one to
three minutes: the top-speed run is 115 s of driving).
"""
import argparse
import json
import math
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
RPM = math.pi / 30.0
ROW = re.compile(r"\s(\S+)\s+(pass|FAIL|MISS|n/a)(\s|$)")
# tee-validate's speed at peak, read as its place (Validation.cpp readPlace)
PLACE_TEXT = re.compile(r"place: (\d+) to (\d+) rpm, centre (\d+) \(highest point (\d+)\)")


CONTENT = None
SIM = None


def run(bin_dir, slug, out_dir):
    path = os.path.join(out_dir, slug + ".txt")
    if not os.path.exists(path):
        # always a content directory named: a tool built from a pinned worktree otherwise reads that worktree's
        # content (tools/common/Paths.h: the checkout it was built from), not this one's (found 25 Nov, 06:15: table L's
        # first run read e43e228b's builds where 1efa3282's were meant)
        cmd = [os.path.join(bin_dir, "tee-validate"), "--simulator", os.path.join(HERE, slug + ".json"),
               "--content", CONTENT or os.path.join(ROOT, "content")]
        if SIM:
            cmd += ["--sim", SIM]
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        with open(path, "w") as f:
            f.write(r.stdout + r.stderr)
    with open(path) as f:
        return f.read()


TONE = {"name": "Idle: no standing tone", "range": [-60, -10], "unit": "dB", "basis": "judgement",
        "source": "the lead's ruling (21:57, the owner heard the first build hum: the in-tank pump at 3.9 kHz, the fan "
                  "at 280 Hz): at warm idle (8 to 14 s) the strongest line above 300 Hz (within 0.2 Hz), A-weighted, "
                  "stands at least 10 dB under the exhaust's whole band from 20 to 300 Hz, A-weighted (judgement: a "
                  "tone within 10 dB of the engine's own note is heard as a hum); measured by report.py on a "
                  "tee-render of p-idle-warm"}


COMB = {"name": "Idle: the clatter's comb (diesel)", "range": [0, 8], "unit": "dB", "basis": "recalled",
        "source": "the lead's ruling (00:33, D2's measure): a turbo diesel's idle is its clatter over a muffled exhaust "
                  "(the vanes closed at idle), so its row is the clatter's prominence, not a tone against the exhaust: at "
                  "warm idle (8 to 14 s) a Welch spectrum (2^16-sample Hann, half overlap), the firing frequency f found "
                  "within 3 %% of the telemetry's, then 10 log10 of the summed peaks within 1.5 Hz of h f over the mean "
                  "within 1.5 Hz of (h + 1/2) f, for the harmonics from 1 to 3 kHz; at most 8 dB, the tone-to-noise "
                  "prominence threshold above 1 kHz of ECMA-74 Annex D (recalled by D2, not read)"}


CROSS = {"name": "Stages: where the high cam passes the low (rpm)", "range": [5500, 5900], "unit": "rpm",
         "basis": "recalled",
         "source": "the lead's ruling (02:17): on a stock engine of the kind the two stages' full-load torque curves cross "
                   "within some 300 rpm of the factory switch: Hondata's tuning help (hondata.com, a tuner's, looked up: "
                   "\"Set the VTEC point to the intersection of the high speed cam and the low speed cam\"; \"stock "
                   "engine 5500-5700 rpm\") and an S2000 owner's \"torque curve intersection to 5800-5900\" (S2KI, a "
                   "forum, a search snippet); measured by report.py: tee-dyno --predict from 3000 to 8500 rpm every 250 "
                   "with each stage held (valve.stageSpeed 1100 rad/s: the low stage throughout; 100: the high), the "
                   "lowest speed ABOVE WHICH the high stage stays ahead (the sustained crossing, the lead's ruling of 25 Nov: the first "
                   "tie on a ragged high-stage curve read 3100 rpm on 223f4301's content), interpolated; past 8500 reads 8500. "
                   "NOTE: the build's low stage is judgement (no source) and its high lobe an aggregator's, so a miss "
                   "may be the card's as much as the model's"}
CROSS_SLUGS = ("two-stage-cam-20",)
CROSS_FIRST = {}   # slug: the old measure's reading (the first tie), printed beside the sustained crossing


def crossing(bin_dir, slug, out_dir, build_path):
    """CROSS: where the held high stage's full-load torque first passes the held low stage's, rpm (cached)."""
    b = json.load(open(build_path))
    curves = {}
    for tag, sp in (("low", 1100.0), ("high", 100.0)):
        path = os.path.join(out_dir, "%s.stage-%s.txt" % (slug, tag))
        if not os.path.exists(path):
            bb = json.loads(json.dumps(b))
            bb["spec"]["valve"]["stageSpeed"] = sp
            src = os.path.join(out_dir, "%s.stage-%s.json" % (slug, tag))
            json.dump(bb, open(src, "w"))
            cmd = [os.path.join(bin_dir, "tee-dyno"), "--predict", "--points", "23", "--from", str(3000 * RPM),
                   "--to", str(8500 * RPM), "--build", src] + (["--sim", SIM] if SIM else [])
            r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
            open(path, "w").write(r.stdout)
        pts = []
        for line in open(path):
            m = re.match(r"\s+(\d+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+\d+\s+\w+", line)
            if m:
                pts.append((float(m.group(1)), float(m.group(2))))
        curves[tag] = sorted(pts)
    lo, hi = curves["low"], curves["high"]
    if not lo or len(lo) != len(hi):
        return None
    d = [h[1] - l[1] for l, h in zip(lo, hi)]

    def at(i):
        f = -d[i - 1] / (d[i] - d[i - 1])
        return lo[i - 1][0] + f * (lo[i][0] - lo[i - 1][0])
    # the old measure (the first tie, kept to be printed beside the new once: the lead's ruling, 25 Nov 22:57)
    first = next((at(i) for i in range(1, len(d)) if d[i - 1] < 0 <= d[i]), lo[0][0] if d[0] >= 0 else lo[-1][0])
    # the sustained crossing: the lowest speed above which the high stage stays ahead (a ragged curve's early tie is
    # not where the cam would be switched)
    neg = [i for i in range(len(d)) if d[i] < 0]
    if not neg:
        sustained = lo[0][0]
    elif neg[-1] == len(d) - 1:
        sustained = lo[-1][0]
    else:
        sustained = at(neg[-1] + 1)
    CROSS_FIRST[slug] = first
    return sustained


TAKEUP = {"name": "Take-up: 90 % of peak torque after the pedal, at a lug (s)", "range": [0, 5], "unit": "s",
          "basis": "cited",
          "source": "the lead's ruling (03:11, D2's reading 03:13): held at 1100 rpm on the dyno (a loaded truck's speed "
                    "barely moves in the seconds the makers quote), the pedal from a fifth (light load) to the floor at 6 s, the time to 90 %% "
                    "of the build's own peak torque (its predicted curve's top). The makers' claims: Detroit's DD15 spec "
                    "sheet \"90%% peak torque in 1.5 seconds\", \"At just over 1100 RPM\"; the older engines' \"four "
                    "seconds\" (the S60, TRUCKiNG Info 2007) and competitors' \"up to 4.4 seconds\" (Detroit's "
                    "brochure); 5 s their slowest with margin (judgement). Not reached in the 34 s read: 34. Printed "
                    "beside it: the time to 90 %% of what it settles at, and the settled torque over the peak"}
TAKEUP_SLUGS = ("tractor-15-inline-six",)
_HD = ("the makers' rated curves of the class (sources section 15): Detroit's DD15 455 bhp / 1550 lb-ft flat from about "
       "975 to 1500 rpm (brochure DDC-EMC-BRO-0192-0820) and the older 1550 lb-ft @ 1100 from about 1000 to 1400-1500 "
       "(DDC-EMC-FLY-0001-1011); the Gen 5 505 / 1850 peaked at about 1100, some 1820 at 1200-1300 (DDC-EMC-FLY-0121-"
       "1121); Cummins' X15 Efficiency Series \"peak torque starting at 950 rpm\", flat to 1300-1400 (Bulletin 5410582), "
       "the ISX15 560 \"from 1150 rpm to 1500 rpm at the full 1850 lb-ft\" (Bulletin 4971488); values at 1100 to 1300 "
       "read off the makers' charts")
LUG = {"name": "Lug: the least torque from 1100 to 1300 rpm over the peak", "range": [0.95, 1.0], "unit": "",
       "basis": "cited",
       "source": _HD + ": 0.98 to 1.00 of the peak there; at least 0.95 (judgement, the charts' reading); read by "
                 "report.py on the build's predicted full-load curve (tee-dyno --predict, 600 rpm to its top step), "
                 "its own points from 1100 to 1300 rpm (never across the spool's edge near 1040 to 1080, card C)"}
LUG_FROM = {"name": "Lug: where the torque first reaches 0.98 of its peak (rpm)", "range": [900, 1200], "unit": "rpm",
            "basis": "cited",
            "source": _HD + ": the plateau starts at 950 to 1150 rpm; 900 to 1200 (judgement, the margin); read by "
                      "report.py on the same predicted curve, interpolated"}


def lug(pts, lug_pts=None):
    """LUG and LUG_FROM from a predicted curve [(rad/s, N m, W)]: min torque at 1100-1300 rpm over the peak, and the
    speed (rpm) where the torque first reaches 0.98 of the peak. `lug_pts`: the curve's own points from 1100 to 1300
    rpm (card C, 04:24: the tractor's spool turns on a knife-edge near 1060 rpm, so the band is read on points of its
    own, never interpolated across 1040 to 1080)."""
    c = [(p[0] / RPM, p[1]) for p in pts]
    peak = max(q for _, q in c)
    if lug_pts:
        b = [(p[0] / RPM, p[1]) for p in lug_pts]
        top = max(peak, max(q for _, q in b))
        merged = sorted(dict(c + b).items())
        return min(q for _, q in b) / top, _first(merged, top)

    def at(r):
        for (r0, q0), (r1, q1) in zip(c, c[1:]):
            if r0 <= r <= r1:
                return q0 + (q1 - q0) * (r - r0) / (r1 - r0)
        return None
    share = min(at(r) or 0.0 for r in (1100.0, 1200.0, 1300.0)) / peak
    return share, _first(c, peak)


def _first(c, peak):
    """The speed (rpm) where the curve [(rpm, N m)] first reaches 0.98 of `peak`, interpolated."""
    for (r0, q0), (r1, q1) in zip(c, c[1:]):
        if q1 >= 0.98 * peak:
            return r0 + (r1 - r0) * max(0.0, (0.98 * peak - q0)) / max(q1 - q0, 1e-9) if q0 < 0.98 * peak else r0
    return c[-1][0]


def plateau(bin_dir, slug, out_dir, build_path, dyno):
    """For a build whose peak torque a stated ceiling holds (basis "held"): the speed (rpm) where the torque first
    reaches 0.98 of its peak on the full engine dyno, on the peak rows' own steps and hold (the lead's ruling, 25 Nov
    22:57: the arg-max of a flat plateau is not a measurement; read where the plateau begins, as the tractor's lug row
    does). Returns (rpm, the arg-max's rpm) (cached)."""
    csv = os.path.join(out_dir, slug + ".plateau.csv")
    if not os.path.exists(csv):
        cmd = [os.path.join(bin_dir, "tee-dyno"), "--build", build_path, "--steps",
               ",".join(str(x) for x in dyno["steps"]), "--settle", str(dyno.get("settle", 5)),
               "--measure", str(dyno.get("measure", 1)), "--csv", csv, "--quiet"] + (["--sim", SIM] if SIM else [])
        subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    if not os.path.exists(csv):
        return None
    rows = [l.strip().split(",") for l in open(csv)][1:]
    c = sorted((float(r[1]), float(r[2])) for r in rows if len(r) > 2)
    if not c:
        return None
    peak = max(q for _, q in c)
    return _first(c, peak), max(c, key=lambda x: x[1])[0]


def takeup(bin_dir, slug, out_dir, build_path, peak):
    """TAKEUP: seconds from the pedal to 90 % of `peak` (N m), and to 90 % of the settled torque, and settled / peak."""
    path = os.path.join(out_dir, slug + ".takeup.txt")
    if not os.path.exists(path):
        wav = os.path.join(out_dir, slug + ".takeup.wav")
        cmd = [os.path.join(bin_dir, "tee-render"), "--build", build_path, "--scenario",
               os.path.join(ROOT, "content", "validation", "scenarios", "p-takeup-1100.json"), "--out", wav,
               "--tel", "engine.torque"] + (["--sim", SIM] if SIM else [])
        subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        rows = []
        with open(wav[:-4] + ".csv") as f:
            next(f)
            for line in f:
                t, q = line.split(",")[:2]
                rows.append((float(t), float(q)))
        for x in (wav, wav[:-4] + ".csv"):
            if os.path.exists(x):
                os.remove(x)
        end = [q for t, q in rows if t >= 36.0]
        settled = sum(end) / max(len(end), 1)
        after = [(t - 6.0, q) for t, q in rows if t >= 6.0]
        t_peak = next((t for t, q in after if q >= 0.9 * peak), 34.0)
        t_set = next((t for t, q in after if q >= 0.9 * settled), 34.0)
        with open(path, "w") as fh:
            fh.write("%.2f %.2f %.1f\n" % (t_peak, t_set, settled))
    v = open(path).read().split()
    return float(v[0]), float(v[1]), float(v[2])


HD_SLUGS = ("tractor-15-inline-six",)
_ICCT = ("WVU for the ICCT (2018, a best-in-class US tractor's 14-15 L six, measured on a chassis dyno, steady state, "
         "fuel weighed, the work the ECU's): at full load 177.1, 178.8, 179.5, 177.8, 181.1 and 200.4 g/kWh at 800 to 1800 "
         "rpm (its Fig. 3.5; on the ECU's fuel, Fig. 3.6, 185.0 to 208.3); the ICCT's certification survey (2015): "
         "\"BTE as evaluated at peak torque ... most engines are 43-44% BTE\" in 2014, 41 %% in 2012 (191 to 205 g/kWh "
         "at 42.8 MJ/kg)")
BSFC = {"name": "BSFC at full load, 1200 rpm (g/kWh)", "range": [175, 205], "unit": "g/kWh", "basis": "cited",
        "source": _ICCT + "; 175 to 205 (the measured and the certified together); read by report.py: p-full-load-1200 "
                          "rendered, ecu.fuelFlow over engine.power, their means from 8 to 10 s"}
LAMBDA_PT = {"name": "Lambda at full load, 1200 rpm", "range": [1.25, 2.5], "unit": "", "basis": "cited",
             "source": "a Volvo D13 (520 hp) study's smoke constraint, \"a minimum of lambda 1.25 is maintained\" "
                       "(Chalmers MSc 2011 with Volvo Powertrain: a design constraint, not a measurement); the top 2.5 "
                       "judgement; read by report.py on the same render, ecu.lambda's mean"}
T3 = {"name": "Before the turbine at rated, 1800 rpm (K)", "range": [600, 950], "unit": "K", "basis": "cited",
      "source": "the same Volvo D13 study's constraint, \"Exhaust temperature Lower than 950 K\" (a design limit, not a "
                "measurement; no truck maker's T3 limit found); the floor 600 judgement; read by report.py: "
                "p-full-load-1800 rendered, boost.turbineInTemp[0]'s mean from 8 to 10 s"}


def held(bin_dir, slug, out_dir, build_path, scen, tels):
    """The means from 8 to 10 s of telemetry fields over a rendered scenario (cached): {field: mean}."""
    path = os.path.join(out_dir, "%s.%s.means.json" % (slug, scen))
    if not os.path.exists(path):
        wav = os.path.join(out_dir, "%s.%s.wav" % (slug, scen))
        cmd = [os.path.join(bin_dir, "tee-render"), "--build", build_path, "--scenario",
               os.path.join(ROOT, "content", "validation", "scenarios", scen + ".json"), "--out", wav,
               "--tel", ",".join(tels)] + (["--sim", SIM] if SIM else [])
        subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        with open(wav[:-4] + ".csv") as f:
            head = next(f).strip().split(",")
            rows = [list(map(float, l.split(","))) for l in f if l.strip()]
        rows = [r for r in rows if 8.0 <= r[0] <= 10.0]
        means = {h: sum(r[i] for r in rows) / max(len(rows), 1) for i, h in enumerate(head)}
        json.dump(means, open(path, "w"))
        for x in (wav, wav[:-4] + ".csv"):
            if os.path.exists(x):
                os.remove(x)
    return json.load(open(path))


def comb_depth(x, sr, fire):
    """D2's comb depth (dB): the firing harmonics from 1 to 3 kHz against the half-way gaps, Welch, A-weighting
    cancelling in the ratio."""
    import numpy as np
    n = 1 << 16
    hop = n // 2
    w = np.hanning(n)
    segs = [x[i:i + n] * w for i in range(0, len(x) - n + 1, hop)]
    if not segs:
        return None
    pw = np.mean([np.abs(np.fft.rfft(g)) ** 2 for g in segs], axis=0)
    f = np.fft.rfftfreq(n, 1.0 / sr)

    def depth(f0):
        top = gap = 0.0
        h = int(np.ceil(1000.0 / f0))
        while h * f0 <= 3000.0:
            a = (f > h * f0 - 1.5) & (f < h * f0 + 1.5)
            b = (f > (h + 0.5) * f0 - 1.5) & (f < (h + 0.5) * f0 + 1.5)
            if a.any() and b.any():
                top += pw[a].max()
                gap += pw[b].mean()
            h += 1
        return top, gap
    best = max((depth(f0) + (f0,) for f0 in np.linspace(fire * 0.97, fire * 1.03, 121)), key=lambda r: r[0])
    return 10 * np.log10(best[0] / best[1]) if best[1] > 0 else None


def tone(bin_dir, slug, out_dir, build_path):
    """The idle's strongest line above 300 Hz against its exhaust band, dB, A-weighted (TONE), cached in out_dir."""
    import struct
    import numpy as np
    path = os.path.join(out_dir, slug + ".tone.txt")
    if not os.path.exists(path):
        wav = os.path.join(out_dir, slug + ".idle.wav")
        cmd = [os.path.join(bin_dir, "tee-render"), "--build", build_path, "--scenario",
               os.path.join(ROOT, "content", "validation", "scenarios", "p-idle-warm.json"), "--out", wav,
               "--tel", "engine.speed"] + (["--sim", SIM] if SIM else [])
        subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        raw = open(wav, "rb").read()
        i = raw.find(b"data")
        n = struct.unpack("<I", raw[i + 4:i + 8])[0]
        x = np.frombuffer(raw[i + 8:i + 8 + n], dtype="<f4").reshape(-1, 2).mean(1)
        sr = 48000
        seg = x[8 * sr:14 * sr]
        pw = np.abs(np.fft.rfft(seg * np.hanning(len(seg)))) ** 2
        f = np.maximum(np.fft.rfftfreq(len(seg), 1.0 / sr), 1.0)
        f2 = f ** 2
        ra = 12194.0 ** 2 * f2 ** 2 / ((f2 + 20.6 ** 2) * np.sqrt((f2 + 107.7 ** 2) * (f2 + 737.9 ** 2)) * (f2 + 12194.0 ** 2))
        pw = pw * (ra / 0.7943) ** 2
        k = int(np.argmax(pw * (f > 300)))
        line = pw[max(k - 1, 0):k + 2].sum()
        band = pw[(f > 20) & (f < 300)].sum()
        b = json.load(open(build_path))
        e = b["spec"]["engine"]
        cyl = e.get("cylinders") or 2 * e.get("rotors", 2)
        fire = b["spec"]["ecu"]["idle"]["speed"] * 30 / np.pi / 60.0 * cyl / 2.0
        cd = comb_depth(x[8 * sr:14 * sr], sr, fire) if b["spec"]["fuel"].get("kind") == "Diesel" else None
        with open(path, "w") as fh:
            fh.write("%.2f %.1f %s\n" % (10 * np.log10(line / band), f[k], "%.2f" % cd if cd is not None else "-"))
        os.remove(wav)
        for extra in (wav[:-4] + ".csv",):
            if os.path.exists(extra):
                os.remove(extra)
    v = open(path).read().split()
    return float(v[0]), float(v[1]), (float(v[2]) if len(v) > 2 and v[2] != "-" else None)


# rows shown and left out of the counts: a build's own stated curve sets them (basis "set", the lead, 04:52), or a
# ceiling it states holds them by construction (basis "held": ecu.torqueMax / powerMax, docs/models/diesel.md, the
# lead's ruling of 25 Nov)
OUT = {"set": "set by the fuel curve", "held": "held by calibration"}


def basis(t):
    """A target's kind of source: cited, recalled or judgement (judgement where its file says none, as the curve's
    sharpest point, the lead's ruling)."""
    return t.get("basis", "judgement")


def parse(text, targets):
    lines = text.splitlines()
    try:
        start = next(i for i, l in enumerate(lines) if l.startswith("target ")) + 1
    except StopIteration:
        return None
    rows = []
    for t, line in zip(targets, lines[start:start + len(targets)]):
        m = ROW.search(line)
        if not m:
            rows.append((t, None, "n/a"))
            continue
        try:
            val = float(m.group(1))
        except ValueError:
            val = None
        st = "FAIL" if m.group(2) == "MISS" else m.group(2)
        # judged again against the range in the file now (tee-validate's own rule), so a band moved on its source
        # counts when an earlier run's output is re-read
        if val is not None and st in ("pass", "FAIL") and "range" in t:
            st = "pass" if min(t["range"]) <= val <= max(t["range"]) else "FAIL"
            # a speed at peak read as its place (tee-validate's row says the span): judged again by the ruled test
            pl = PLACE_TEXT.search(line)
            if pl and t.get("place") != "point":
                span = {"from": float(pl.group(1)) * RPM, "to": float(pl.group(2)) * RPM,
                        "centre": float(pl.group(3)) * RPM}
                lo, hi = sorted(t["range"])
                st = "pass" if place_passes(span, lo, hi) else "FAIL"
                tops = re.search(r"two tops: ([\d to,]+)", line)
                t = dict(t, shown="%s to %s rpm, centre %s (highest point %s)" % pl.groups()
                         + ("; two tops: " + tops.group(1).strip() if tops else ""))
        rows.append((t, val, st))
    return rows


def show(t, v):
    """A measured or target value in a person's units."""
    if v is None:
        return "-"
    unit = t.get("unit", "")
    if unit == "W":
        return "%.0f kW" % (v / 1000)
    if unit == "rad/s":
        return "%.0f rpm" % (v / RPM)
    if unit.startswith("Pa"):
        return "%.2f bar" % (v / 1e5)
    if unit == "m/s" and "speed" in t["name"].lower() or t["name"].startswith("Quarter mile: trap"):
        return "%.0f km/h" % (v * 3.6)
    if unit == "m/s":
        return "%.1f m/s" % v
    if unit == "s":
        return "%.2f s" % v
    if unit == "K":
        return "%.0f K" % v
    if unit == "N m":
        return "%.0f N m" % v
    if unit == "%":
        return "%.1f %%" % v
    if unit == "fraction":
        return "%.2f" % v
    return "%.3g" % v


def meas(t, v):
    """A row's measured value as printed: the peak's place where it has one (smoothed), else show."""
    return t.get("shown") or show(t, v)


def rng(t):
    a, b = t["range"]
    return "%s to %s" % (show(t, a), show(t, b))


def curve(bin_dir, slug, out_dir, build_path, plan, tag="curve"):
    """The predicted curve at tee-validate's own spacing (Validation.cpp: one point every 15 rad/s, 8 to 48 points),
    from tee-dyno --predict, cached as out_dir/<slug>.curve.csv: [(rad/s, N m, W)]."""
    path = os.path.join(out_dir, slug + "." + tag + ".txt")
    if not os.path.exists(path):
        n = min(max(int((plan["to"] - plan["from"]) / 15.0) + 1, 8), 48)
        cmd = [os.path.join(bin_dir, "tee-dyno"), "--predict", "--points", str(n), "--from", str(plan["from"]),
               "--to", str(plan["to"]), "--build", build_path]
        if SIM:
            cmd += ["--sim", SIM]
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        with open(path, "w") as f:
            f.write(r.stdout)
    pts = []
    with open(path) as f:
        for line in f:   # the printed table: rpm, torque N m, power kW, cycles, settled
            m = re.match(r"\s+(\d+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+\d+\s+(\w+)", line)
            if m:
                # (the fourth: settled; the lead's ruling, 05:55: a row never passes on a point flagged unsettled)
                pts.append((float(m.group(1)) * RPM, float(m.group(2)), float(m.group(3)) * 1000.0,
                            m.group(4) == "yes"))
    return sorted(pts)


PEAK_SHARE, PEAK_BRIDGE = 0.02, 2   # host/include/tee/Predict.h: kPeakShare, kPeakBridge


def peak_place(speeds, values, share=PEAK_SHARE, bridge=PEAK_BRIDGE):
    """Where a peak is (host/src/Predict.cpp's peakPlace, the lead's ruling of 22 Dec 00:25 and 00:40): every span of
    points within `share` of the curve's highest value, a span contiguous but for runs of at most `bridge` points under
    the floor. The highest point's span first, the rest by their own highest, higher first. Each: a dict of from, to,
    centre, speed (its highest point's), value, points (within the share)."""
    if not values:
        return []
    floor = (1.0 - share) * max(values)
    spans, cur, gap = [], None, 0
    for s, v in zip(speeds, values):
        if v >= floor:
            if cur is None or gap > bridge:
                if cur is not None:
                    spans.append(cur)
                cur = {"from": s, "to": s, "speed": s, "value": v, "points": 0}
            cur["to"] = s
            cur["points"] += 1
            if v > cur["value"]:
                cur["speed"], cur["value"] = s, v
            gap = 0
        elif cur is not None:
            gap += 1
    if cur is not None:
        spans.append(cur)
    for sp in spans:
        sp["centre"] = 0.5 * (sp["from"] + sp["to"])
    return sorted(spans, key=lambda sp: -sp["value"])


def place_passes(span, lo, hi):
    """The ruled test (22 Dec 00:25): the span reaches into the band, and its centre lies within the band widened by
    half the band's own width."""
    w = hi - lo
    return span["to"] >= lo and span["from"] <= hi and lo - 0.5 * w <= span["centre"] <= hi + 0.5 * w


def smoothed(rows, pts):
    """The lead's ruling (18:13): the predicted curve's peaks read as the three-point mean (a real dyno's curve is
    averaged over hundreds of rpm), and the curve's sharpest point (the largest excess of a point over the mean of its
    two neighbours, %) a target of its own, a miss over 5 %. Changes the dyno rows of `rows` in place."""
    # leave out the points on the limiter or below running (torque under a tenth of the curve's best): their cut
    # would make a tooth of the point beside them
    if pts:
        top = max(p[1] for p in pts)
        pts = [p for p in pts if p[1] > 0.1 * top]
    if len(pts) < 3:
        return rows
    sm = [(pts[i][0], (pts[i - 1][1] + pts[i][1] + pts[i + 1][1]) / 3.0, (pts[i - 1][2] + pts[i][2] + pts[i + 1][2]) / 3.0)
          for i in range(1, len(pts) - 1)]
    tq = max(sm, key=lambda p: p[1])
    pw = max(sm, key=lambda p: p[2])
    # a peak read off a point flagged unsettled, or beside one, is not a pass (the lead, 05:55)
    loose = set()
    for name, best in (("torque", tq), ("power", pw)):
        i = [p[0] for p in pts].index(best[0])
        if not all(len(p) < 4 or p[3] for p in pts[i - 1:i + 2]):
            loose.add(name)
    # the tooth is looked for where a dyno's curve is drawn: from 1500 rpm (the full-load points near idle swing
    # widely: the start of a curve, not its shape)
    band = [p for p in pts if p[0] >= 1500.0 * RPM]
    sharp = max([100.0 * (band[i][1] / (0.5 * (band[i - 1][1] + band[i + 1][1])) - 1.0)
                 for i in range(1, len(band) - 1)] or [0.0])
    vals = {"Peak torque": tq[1], "Speed at peak torque": tq[0], "Peak power": pw[2], "Speed at peak power": pw[0]}
    out = []
    for t, v, st in rows:
        if t["name"] in vals and "dyno" in t and "steps" not in t["dyno"]:
            v = vals[t["name"]]
            st = "pass" if t["range"][0] <= v <= t["range"][1] else "FAIL"
            if t["name"].startswith("Speed at peak") and t.get("place") != "point":
                # the peak's place (the lead's ruling, 22 Dec): the span within 2 % of the raw curve's highest point,
                # judged by place_passes; printed with its centre and the highest point's own speed
                k = 1 if "torque" in t["name"] else 2
                spans = peak_place([p[0] for p in pts], [p[k] for p in pts])
                lo, hi = sorted(t["range"])
                first = spans[0]
                v = first["centre"]
                st = "pass" if place_passes(first, lo, hi) else "FAIL"
                shown = "%.0f to %.0f rpm, centre %.0f (highest point %.0f)" % (
                    first["from"] / RPM, first["to"] / RPM, first["centre"] / RPM, first["speed"] / RPM)
                if len(spans) > 1:
                    shown += "; two tops: " + ", ".join("%.0f to %.0f" % (sp["from"] / RPM, sp["to"] / RPM)
                                                       for sp in spans[1:])
                t = dict(t, shown=shown)
            if ("torque" if "torque" in t["name"] else "power") in loose:
                st = "unsettled"
        out.append((t, v, st))
    t = {"name": "The curve's sharpest point", "range": [0, 5], "unit": "%",
         "source": "a real engine's full-load curve has no tooth: the largest excess of any point of the predicted curve "
                   "over the mean of its two neighbours, a miss over 5 % (the lead's ruling, 18:13)"}
    out.append((t, sharp, "pass" if sharp <= 5 else "FAIL"))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", default=os.path.join(ROOT, "build-dev", "bin"))
    ap.add_argument("--from", dest="src", default=os.path.join(ROOT, "out", "validation-archetypes"))
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--existing", action="store_true", help="only the archetypes whose tables are in --from already")
    ap.add_argument("--only", default=None, help="comma-separated slugs: only these archetypes")
    ap.add_argument("--out", default=os.path.join(ROOT, "docs", "manual", "validation.md"))
    ap.add_argument("--sim", default=None, help="the simulator's directory (a worktree pinned at a commit)")
    ap.add_argument("--content", default=None, help="another content/ to run tee-validate on (its builds)")
    ap.add_argument("--commit", default=None, help="the commit the tables were run at (default: HEAD now)")
    a = ap.parse_args()
    global CONTENT, SIM
    CONTENT = a.content
    SIM = a.sim
    os.makedirs(a.src, exist_ok=True)
    slugs = sorted(f[:-5] for f in os.listdir(HERE) if f.endswith(".json"))
    if a.only:
        slugs = [s for s in slugs if s in a.only.split(",")]
    if a.existing:
        slugs = [s for s in slugs if os.path.exists(os.path.join(a.src, s + ".txt"))]
    docs = {s: json.load(open(os.path.join(HERE, s + ".json"))) for s in slugs}
    builds = {s: json.load(open(os.path.join(a.content or os.path.join(ROOT, "content"), docs[s]["build"]))) for s in slugs}
    with ThreadPoolExecutor(a.jobs) as ex:
        texts = dict(zip(slugs, ex.map(lambda s: run(a.bin, s, a.src), slugs)))
    results = {s: parse(texts[s], docs[s]["targets"]) for s in slugs}
    # the idle's standing tone, measured here (tee-validate has no spectral measure)
    content_dir = a.content or os.path.join(ROOT, "content")
    with ThreadPoolExecutor(a.jobs) as ex:
        tones = dict(zip(slugs, ex.map(lambda s: tone(a.bin, s, a.src, os.path.join(content_dir, docs[s]["build"])),
                                       slugs)))
    for s_ in slugs:
        if results[s_] is None:
            continue
        d, hz, cd = tones[s_]
        if cd is not None:
            # a diesel: the clatter's comb (the lead's ruling, 00:33), not the tone against the exhaust
            results[s_].append((COMB, cd, "pass" if COMB["range"][0] <= cd <= COMB["range"][1] else "FAIL"))
        else:
            results[s_].append((dict(TONE, line=hz), d, "pass" if TONE["range"][0] <= d <= TONE["range"][1]
                                else "FAIL"))
    content = a.content or os.path.join(ROOT, "content")
    for s_ in slugs:
        if s_ in TAKEUP_SLUGS and results[s_] is not None:
            # the build's own peak torque: its predicted curve from 600 rpm to its rows' top dyno step (a governed
            # diesel's rows are stepped; its peak sits low, near 1000 rpm)
            tops = [max(t["dyno"]["steps"]) for t in docs[s_]["targets"] if "dyno" in t and "steps" in t["dyno"]]
            plan_ = {"from": 600 * RPM, "to": max(tops)} if tops else None
            if plan_:
                pts_ = curve(a.bin, s_, a.src, os.path.join(content, docs[s_]["build"]), plan_)
                peak = max(p[1] for p in pts_)
                band_ = curve(a.bin, s_, a.src, os.path.join(content, docs[s_]["build"]),
                              {"from": 1100 * RPM, "to": 1300 * RPM}, tag="lug")
                sh, fr = lug(pts_, band_)
                tp, ts, st_ = takeup(a.bin, s_, a.src, os.path.join(content, docs[s_]["build"]), peak)
                loose = [round(p[0] / RPM) for p in band_ if len(p) > 3 and not p[3]]
                lug_row, from_row = LUG, LUG_FROM
                if loose:
                    # the band's points flagged unsettled (the lead, 05:55): the share reads the held engine at 1100 rpm
                    # (the take-up's settled torque) where that is lower, and the plateau's start is not read
                    sh = min(sh, st_ / peak)
                    lug_row = dict(LUG, source=LUG["source"] + "; the curve's points at %s rpm flagged unsettled: read "
                                   "with the engine held at 1100 rpm for 34 s, %.0f N m" % (", ".join(map(str, loose)), st_))
                    from_row = dict(LUG_FROM, source=LUG_FROM["source"] + "; the curve's points at %s rpm flagged "
                                    "unsettled: not read" % ", ".join(map(str, loose)))
                results[s_].append((lug_row, sh, "pass" if LUG["range"][0] <= sh <= LUG["range"][1] else "FAIL"))
                results[s_].append((from_row, fr, "unsettled" if loose else
                                    "pass" if LUG_FROM["range"][0] <= fr <= LUG_FROM["range"][1] else "FAIL"))
                row = dict(TAKEUP, source=TAKEUP["source"] + "; read: to 90 %% of settled %.2f s, settled %.0f N m = "
                           "%.0f %% of the peak %.0f; the climb from 800 to 1300 rpm at full load (N2's take-up tool, 19 to 20 s on 25 Nov) not measured here"
                           % (ts, st_, 100.0 * st_ / peak, peak))
                results[s_].append((row, tp, "pass" if TAKEUP["range"][0] <= tp <= TAKEUP["range"][1] else "FAIL"))
        if s_ in HD_SLUGS and results[s_] is not None:
            bp = os.path.join(content, docs[s_]["build"])
            m12 = held(a.bin, s_, a.src, bp, "p-full-load-1200", ["ecu.fuelFlow", "engine.power", "ecu.lambda"])
            m18 = held(a.bin, s_, a.src, bp, "p-full-load-1800", ["boost.turbineInTemp[0]"])
            for row, v in ((BSFC, m12["ecu.fuelFlow"] / max(m12["engine.power"], 1.0) * 3.6e9),
                           (LAMBDA_PT, m12["ecu.lambda"]), (T3, m18["boost.turbineInTemp[0]"])):
                results[s_].append((row, v, "pass" if row["range"][0] <= v <= row["range"][1] else "FAIL"))
        if s_ in CROSS_SLUGS and results[s_] is not None:
            x = crossing(a.bin, s_, a.src, os.path.join(content, docs[s_]["build"]))
            if x is not None:
                results[s_].append((CROSS, x, "pass" if CROSS["range"][0] <= x <= CROSS["range"][1] else "FAIL"))
    # a held peak's speed: where its plateau begins, not the arg-max of a flat line (the lead's ruling, 25 Nov 22:57)
    for s_ in slugs:
        held_pk = next((t for t in docs[s_]["targets"] if t["name"] == "Peak torque" and t.get("basis") == "held"), None)
        if held_pk is None or results[s_] is None:
            continue
        got = plateau(a.bin, s_, a.src, os.path.join(content, docs[s_]["build"]), held_pk["dyno"])
        if got is None:
            continue
        for i, (t, v, st) in enumerate(results[s_]):
            if t["name"] == "Speed at peak torque":
                lo, hi = sorted(t["range"])
                v2 = got[0] * RPM
                t2 = dict(t, name="Speed at peak torque (where its plateau begins)",
                          source=t["source"] + "; read where the torque first reaches 0.98 of its peak (a held ceiling "
                          "makes the peak a flat line, whose arg-max is no measurement: it read %.0f rpm)" % got[1])
                results[s_][i] = (t2, v2, "pass" if lo <= v2 <= hi else "FAIL")
    for s_ in slugs:
        plan = next((t["dyno"] for t in docs[s_]["targets"] if "dyno" in t and "steps" not in t["dyno"]), None)
        if plan and results[s_] is not None:
            pts = curve(a.bin, s_, a.src, os.path.join(content, docs[s_]["build"]), plan)
            results[s_] = smoothed(results[s_], pts)

    commit = a.commit or subprocess.run(["git", "rev-parse", "--short", "HEAD"], capture_output=True, text=True,
                                        cwd=ROOT).stdout.strip()
    out = ["# How right is it?", "", "*Run at commit `%s`.*" % commit, "",
           "*Generated by `content/validation/archetypes/report.py` from `tee-validate --simulator` on each archetype "
           "(`content/validation/archetypes/`). Do not edit by hand: run it again.*", "",
           "Each archetype build is held to what an engine and car of its kind measure as: published figures, "
           "textbook ranges and rules of thumb, each target with its source in its file. Only the invariants (it "
           "starts, stays within full scale, holds its limiter, pulls away, stops at the key) must pass; every other "
           "miss is reported, not failed. **The misses are the simulator's to-do list.**", "",
           "Peak power and torque: naturally aspirated archetypes on the predicted dyno curve (steady full-throttle points, "
           "warm, `tee-dyno --predict` at tee-validate's 48 points), read as its THREE-POINT MEAN (a real dyno's curve is "
           "averaged over hundreds of rpm: one sharp point must not decide a target), with the curve's sharpest point a "
           "target of its own (a miss over 5 %). The SPEED at a peak is read as its PLACE: the span of points within 2 % of "
           "the curve's highest (gaps of up to two points bridged), which passes when it reaches into the band and its "
           "centre lies within the band widened by half its width; printed as the span, its centre and the highest "
           "point's own speed, with any second top within 2 % (a row marked \"place\": \"point\" is read as before). "
           "Boosted ones on the full engine dyno, nine steps held 5 s and measured 1 s "
           "(the predicted curve reads a boosted engine some 10 % high: its slow states do not settle). The rest "
           "on the scenarios of "
           "`content/validation/scenarios/` (`p-*`), in the build's own air (15 C, 101.3 kPa).", ""]

    # the invariants that fail, by name, at the top (the lead's ask: a regression must be visible here, not in row 400)
    failing = {}
    for s_ in slugs:
        for t, v, st in results[s_] or []:
            if t["name"].startswith("Invariant") and st != "pass":
                failing.setdefault(t["name"].replace("Invariant: ", ""), []).append(builds[s_]["name"])
    if failing:
        out += ["**Invariants failing:** " + "; ".join("%s: %s" % (k, ", ".join(v)) for k, v in failing.items()) + ".", ""]
    else:
        out += ["**Invariants failing:** none: every archetype starts warm and runs, stays within full scale, holds its "
                "limiter, pulls away and stops at the key.", ""]

    # the summary
    out += ["## The archetypes at a glance", "",
            "| Archetype | Peak power (target) | Peak torque (target) | Warm idle (target) | Quarter mile | Top speed | Invariants |",
            "|---|---|---|---|---|---|---|"]
    def cell(rows, name):
        for t, v, st in rows:
            if t["name"] == name:
                mark = (" (%s)" % OUT[basis(t)] if basis(t) in OUT else
                        "" if st == "pass" else (" **miss**" if st == "FAIL" else " n/a"))
                return "%s (%s)%s" % (meas(t, v), rng(t), mark)
        return "-"
    for s in slugs:
        rows = results[s]
        if rows is None:
            out.append("| %s | did not run | | | | | |" % builds[s]["name"])
            continue
        inv = [st for t, v, st in rows if t["name"].startswith("Invariant")]
        qt = [(t, v, st) for t, v, st in rows if t["name"].startswith("Quarter mile")]
        q = "-" if not qt else "%s at %s%s" % (show(qt[0][0], qt[0][1]), show(qt[1][0], qt[1][1]),
                                                "" if all(x[2] == "pass" for x in qt) else " **miss**")
        out.append("| %s | %s | %s | %s | %s | %s | %d of %d |" % (
            builds[s]["name"], cell(rows, "Peak power"), cell(rows, "Peak torque"), cell(rows, "Warm idle"), q,
            cell(rows, "Top speed"), inv.count("pass"), len(inv)))
    out.append("")

    # the misses, by target
    by = {}
    for s in slugs:
        for t, v, st in results[s] or []:
            if st != "pass" and basis(t) not in OUT:
                by.setdefault(t["name"], []).append((s, t, v, st))
    # rows a build's own stated curve sets (basis "set") are shown, not counted (the lead, 04:52)
    total = sum(len([x for x in (r or []) if basis(x[0]) not in OUT]) for r in results.values())
    missed = sum(len(v) for v in by.values())
    out += ["## The misses, target by target", "",
            "%d targets over %d archetypes; %d missed or not measurable. Each line: the archetype, what was measured, "
            "the range it should be in." % (total, len(slugs), missed), ""]
    # what the table is measured against (the lead, 20:23): every target by the kind of its source, and its misses
    kinds = {"cited": [0, 0], "recalled": [0, 0], "judgement": [0, 0]}
    for s in slugs:
        for t, v, st in results[s] or []:
            if basis(t) in OUT:
                continue
            k = kinds[basis(t)]
            k[0] += 1
            k[1] += st != "pass"
    line = ("**Missed: %d of %d** (%d of %d cited, %d of %d recalled, %d of %d judgement). *Cited*: a page, a "
            "figure, a standard or a maker's datum looked up and named in its source; *recalled*: a maker's figure or "
            "a textbook range written from memory, believed right; *judgement*: a band set because it seemed "
            "reasonable, which catches a wild value but is no reason to move the model toward it." %
            (missed, total, kinds["cited"][1], kinds["cited"][0], kinds["recalled"][1], kinds["recalled"][0],
             kinds["judgement"][1], kinds["judgement"][0]))
    out[out.index("## The archetypes at a glance")] = line + "\n\n## The archetypes at a glance"
    out += [line, ""]
    # the worst five, by how far outside its range, with each one's kind
    worst = []
    for s in slugs:
        for t, v, st in results[s] or []:
            if st == "FAIL" and v is not None and "range" in t and basis(t) not in OUT:
                lo, hi = sorted(t["range"])
                ref = lo if v < lo else hi
                if ref:
                    worst.append((abs(v - ref) / abs(ref), s, t, v))
    worst.sort(key=lambda w: -w[0])
    out += ["**The worst five** (by how far outside the range, as a share of its nearer edge):", ""]
    out += ["%d. %s, %s: %s against %s (%.0f %% out; %s)" % (i + 1, builds[s]["name"], t["name"], meas(t, v), rng(t),
                                                            100 * d, basis(t)) for i, (d, s, t, v) in enumerate(worst[:5])]
    out.append("")
    order = sorted(by, key=lambda n: (not n.startswith("Invariant"), -len(by[n])))
    for name in order:
        out += ["### %s (%d; %s)" % (name, len(by[name]), basis(by[name][0][1])), ""]
        src = by[name][0][1]["source"]
        out += ["*Source: %s.*" % src.rstrip("."), ""] if name not in ("Peak power", "Peak torque", "Speed at peak power",
                                                                      "Speed at peak torque") else \
               ["*Source: each kind's published figures, named in its build's notes and its validation file.*", ""]
        out += ["| Archetype | Measured | Should be |", "|---|---|---|"]
        for s, t, v, st in by[name]:
            out.append("| %s | %s%s | %s |" % (builds[s]["name"], meas(t, v), " (n/a)" if st == "n/a" else "", rng(t)))
        out.append("")
    with open(a.out, "w") as f:
        f.write("\n".join(out))
    print("%d archetypes, %d targets, %d missed" % (len(slugs), total, missed))


if __name__ == "__main__":
    main()
