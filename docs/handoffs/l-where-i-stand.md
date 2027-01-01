# L: where I stand at the owner's pause (1 Jan 2027, written 12:05 UTC)

**Nothing of mine is running.** No renders, tests or drivers are going. My one reminder (`trig_01PDJXyEnm5VxaN6noTQ38eu`)
fired at 10:53 and ended itself. No watcher or wake-up of mine is set.

## Done and measured

- **`l-firing-trim-v2`** (21214092, replaces ea37104c): filed, VER-G GO on the difference (section 81), P laid it (with
  `h2-size-alone` beneath: sim 44b9681d without the port, 1f2c9bed with it). IE-C's Windows look is still to come.
- **`l-firing-trim-first-level`** (bb858421, tests only): filed behind it, VER-G GO (section 75).
- K's shards of `listen.sim`: my lend given for six, `--order decl` (K has filed).
- **The cabin card's first question**, `l-cabin-coherence.md` section 7: none of three box cabins takes the Driver's
  flipped count to 5 (8 → 10, 10 → 10, 10 → 17). The lead now tells the owner "keep today's sign" as a written deviation.
- **`l-gain-census.md`:**
  - The census's trims were WITHDRAWN: `spec.sound.level` acts before the compressor. The right trims to −3 dB are
    flat-plane 4.5 −19.2, V12 −17.3 (−17.4 on G's v2), V8 preset −10.8.
  - What the squash sounds like: three pairs of clips given to the owner at 11:36.
  - Over G's pipe v2: one more build on the limiter, the twin-turbo flat-plane 3.9, at −4 dB.
  - N3's real engine: some 30 dB rise at full load.
  - **The simulator's own rise before the output stage:** +0.2 to +15.6 LU at the Tailpipe, −1.2 to +4.6 at the seat.
    The output stage takes 7.5 to 16.4 LU at the Tailpipe on the three loudest, and almost nothing elsewhere.
    Sent to G, N1 (through N4) and the lead.

## Open, with the exact next step

1. **The owner's three level options, clips at the Tailpipe** (flat-plane 4.5 and V8 preset): today; trims a build
   (−19.2, −10.8); a lower fixed gain with the compressor's knee moved. I offered it to the lead at 12:01 and it is not
   asked for yet.
   - Next step: on the lead's word, a scratch copy of `main`'s sim with `finish1`'s staging and knee changed, rendered on
     `out/xclip/s/*.json`.
2. **`l-one-intake-voice-v2`:** held until G's next form (v3, the pipes' mean over one cycle) is cut.
   - Next step: lay v2 over (B) + G's sum, and read the five turbo builds' roar against N3's figures
     (`n3-turbo-air-balance.md`: a turbo takes ~15 dB(A) off the intake's pulsing; the seat's hiss 20 or more under the
     engine when clean).
3. **My next tests file** must carry `CHECK(h.gainStep <= bound)` in `FiringTrimTest`'s quick case (VER-G's remark on
   its section 75, the lead's ruling of 07:57). I tell K before I add any long `[sim]` case (the shards cut in declared
   order).
4. **G and N1:** if they want the simulator's rise broken down by source group or third octave, it is theirs to ask.
   Nothing of mine waits on it.
5. The cabin's airborne-modes card is back on my list, no hurry, as a cabin's own sound.

## Owed to another session

Nothing unsent. Every result above was sent before 12:02.

## Where the scratch is (not committed; a container change can lose it)

`/tmp/claude-0/s/481496050230/scratchpad/`:
- `tp`: the patch commits, `tb` and `tg`: the (B) trees, with and without G's v2;
- `cab`: the cabin probe; `rawsim`: the raw-rise probe; `mainsim`: `main`'s sim.
- `out/xclip/` holds the clips and `predictions.txt`.
