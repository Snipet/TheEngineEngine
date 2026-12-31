# The night's coin: X's model, and its rows (for VER-S, 31 Dec)

Written by X. VER-S asked for the rows to write its own model; these are X's inputs and scripts as they were run.

## The files

- `v4-old-night-rows.txt`: every `copies`, `combo`, `BIMODAL`, `NEAR` and `reference` line of v4's old-simulator
  night (F, sim 45adf5c7, 141 entries, 02:16:13 to 05:05:47). The log's sha256 begins a6f2663537931fb7.
  - A `copies` line is one row-event: `copies | <combo> | <build> | <scenario> | <event> | bound <b> | <each copy's
    figure>`, the copies in the judge's order (copy 0 first).
  - A row "ok (known findings only)" in its `combo` line is held by Known; X's model leaves its row-events out, and
    the one `BIMODAL` row-event too.
- `bound-scatter-80.txt`: b/b0 for an 80-copy reference re-drawn, by bootstrap (23,800 draws). X's "widened" reading
  is 1 + 1.65 (x - 1), set to Combo.cpp's measured re-draw of 1.6 % at the median. VER-S's t4 is its own.
- The scripts, run from X's scratch directory (paths inside them are relative to it):
  - `mech.py`: the rows and the bound readings;
  - `mech2.py`: the same with the judge's entry to copies (copy 0 over 0.80, any of 5 over the bound);
  - `ruled.py`: the ruled design;
  - `halfref.py`: the bootstrap of the kept references (it reads files on X's machine, hence the text file above).

- `v4-window-night-rows.txt` (added 31 Dec, after 12:26:39): the same lines of v4's night on the window's tree
  (b4e2f4f6, sim 4426ef63; 141 of 141 green, 08:52:05 to 12:19:35; the log's sha256 begins with the figure in the
  commit), and its `X0 |` lines: each row's copy-0 figure at each event, `<event>=<copy 0 of its bound>@<its width>;`.
  The width is the judge's own (widthAt): every row near its bound there has 0.02. This night and N4's half night
  share `sim` and seeds and read the same: they are one draw.

- `flip-by-time-turbo-six-81.txt`, `flip-by-time-v8-81.txt` (31 Dec, measure (d), the window's sim 4426ef63): each
  flip reference played at 81 copies by time. `XBT | <copy> | <dT> | <the flip's time> | <its worst step excess in t
  to t + 0.3 s, %a>`; `XBW | <copy> | <dT> | <the whole run's excess, %a>`. `xbt.py` re-draws the bound (1.76 x the
  median) from n of them by bootstrap. The probe's measure (stepExcess over the window) is not the judge's window
  measure: it met the judge's figure for one row of three checked, so the spreads, not the absolute figures, are its use.

## Not in these rows

- **Each row's width on the old night.** Its log does not print the window counts; the window night's do (above).
- **Rows that took no copies that night:** a row with every window under 0.80 of its bound at copy 0 printed no
  `copies` line.
