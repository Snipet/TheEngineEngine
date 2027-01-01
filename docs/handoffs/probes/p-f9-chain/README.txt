The bake's chain on the window's 23 (2e54660f) + H2's F9 (h2-idle-cold-start-F9-NOT-FILED.patch, sha256 60c22acd,
not filed; sim d7725037), 30 Dec 20:59-21:30 UTC, on the 23's tools. Gates 31/31 before and after; cams.py 1238 s, no cam
kept the formula; bake-maps.json 07159b07. Against the 23's bake 958ef458: knockLimit 28/28, camIn 14/14, stillKnocking
4/4 cells EQUAL; keys only (58 of 59 files differ in key fields alone; one byte-equal).
The idle gate's rows (gate.py: tee-render, the gate's scenarios and windows, the 23's baked builds under each sim;
s23.tsv, f9.tsv): 29 equal to the third decimal; two move inside their bands:
  straight-six-32-high-rev cold 1105.666 -> 1105.584 rpm, sd 2.567 -> 2.781;
  big-block-74-pushrod-v8 WARM 649.968 -> 650.073 rpm, sd 5.293 -> 4.732 (catches 0.527 s, sags to 535 rpm, 115 under
  650: F9's window; traces part at 1.733 s, at most 32 rpm; tee-render repeats to the byte under each sim).
