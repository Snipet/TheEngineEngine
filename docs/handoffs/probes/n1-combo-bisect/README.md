# n1-combo-bisect: a combo row judged by the nightly's own judge at any tree's sim and content

Build `tee-tests-combo` once, at the window's head. For each point, extract its `sim/` and `content/` with
`git archive <commit> sim content | tar -x -C <dir>`. Then run the hidden case:

    TEE_SIM_DIR=<dir>/sim TEE_CONTENT_DIR=<dir>/content BOUNDPROOF="<archetype> <tour|pull> <a.model+b.model+...>" \
      bin/tee-tests-combo "the nightly bound's proof: one case judged against its reference's lowest copy"

For a shipped build as built: `BOUNDPROOF="corpus <stem> <scenario>"`.

It prints:
- the reference's five copies and its bound, max(2 x lowest, highest copy);
- the row's excess against that bound (`combo | ... | excess A of B`), or per window (`window | dT | event | excess | at | over | bound`).

`one.sh <point> <row>` runs one row of `rows.txt` against `$B/<point>`. `parse.py` prints the grid: excess/bound=ratio a
row, for each point, with the flat-plane read at its shift 2-3 window. 18 to 30 s a row; four in parallel.

Checked: at 1d41b0ad it reproduces K's soak to the digit on all twelve rows; at 2ad8e81 all twelve are under.
