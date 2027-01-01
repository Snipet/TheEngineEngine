One-build variants of the tables' window's content (1d41b0ad) for flat-plane-v8-39-twin-turbo, for N1's and VER-S's
trace of its 2-3 floored (P, 31 Dec 06:4x). Each folder holds the two files to put over a checkout of 1d41b0ad's
content/builds (archetypes/ and parts/tunes/); every other file is 1d41b0ad's as shipped.
  knock-main: ecu.maps.knockLimit (z and its load axis y) set back to b8aa4a4's (main's: every cell 0); camIn as shipped.
  cam-main:   ecu.maps.camIn (z) set back to b8aa4a4's; knockLimit as shipped.
  both-main:  both set back.
Nothing else in the files differs from 1d41b0ad's (checked by parsed JSON; the files are re-indented, values intact).
The keys are left as shipped, so a bake service would read these tables stale; the combo harness does not run one and
plays a table as it stands, its use set by the Auto switches alone (ecu.fm:478; telemetry ecu.knockTable: 1 when the
knock table is in force).
  flat-plane-45-cam-rows-45: flat-plane-v8-45's camIn at 2100, 5400 and 6500 rpm, full load (y 0.95 and 3.0), set to 45 (the 4.5, if that is the build meant); all else 1d41b0ad's.
  cam-row-<rpm>: flat-plane-v8-39-twin-turbo's camIn with only that one row set back to b8aa4a4's (main's); all else 1d41b0ad's (for VER-S's which-cell trace, 07:0x).
