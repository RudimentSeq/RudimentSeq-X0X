# RudimentSeq on X0X

This tree is a fork of [X0X](https://github.com/charlesvestal/fm1-x0x) by Charles Vestal (itself a fork of
[Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita), with RudimentSeq's rudiments added to the drum
machines and the 303s. GPL-3.0-only, as X0X and Felucca are (LICENSE, LICENSING.md). The modifications are
Copyright (C) 2026 RudimentSeq (rudimentseq.com), released under the same licence. This file is the notice of
modification that section 5(a) of the licence asks for: the changes are listed under Changes below, build by build.

Upstream base: X0X v1.3.1, commit 37dbb02 ("Newer FM-1s' screen: M-VAVE's own ST7789V setup after the reset").
Every credit X0X carries is kept; X0X is Charles Vestal's name and work, and this fork is not X0X.

Contact: jem@rudimentseq.com. The rudiments and their table are RudimentSeq's (rudimentseq.com). The user guide
is docs/RUDI-GUIDE.md; this file is the developer's notes.

## RUDI: rudiments into the drums

A rudiment is a sticking: a row of hits for the right and the left hand (R L R R  L R L L is a paradiddle), some
accented, some grace notes, some rests. In X0X each hand becomes a track of the 909 or the 808, and the sticking is
printed along the part's steps.

- **ARP** on the 909 or the 808 opens the generator (the same view TB-3PO has on the 303s). Again: its next page.
- **RUDIMENT** page: RUDMT (the rudiment, 1-174), R TRK and L TRK (the hands' tracks; SD and RS to start), LIVE.
- **LIVE** on: while PLAY runs, the two hand tracks play the rudiment straight from the generator instead of their
  step rows, so every knob turn, key and deal is heard on the next step, in time with the kit. Nothing is written.
  The part page shows what LIVE plays on those two rows (their names in white, the hits hollow: played, not
  written; a solid brick is always a written step). Saved with the pattern.
- **PRINT** page: RATE (1X: a hit a step; 1.5X: a hit every one and a half steps, the gaps 1, 2, 1, 2, so the sticking
  walks in three-step feet over the bar; 2X: every second step; 3X, 4X: every third, fourth; build 6: 1.33X, 1.67X,
  2.5X, 3.5X, nine rates 1X .. 4X on the knob; above 1X a 303 note holds to the next hit), ACCENT (the accented hits go into the accent row
  too; with LIVE, an accented hit plays at full velocity), MODE (REPL: the hands' rows are replaced; ADD: added to),
  START (the step the sticking starts on).
- **OCT+** prints the rudiment, looped to the part's length. **OCT-** deals one at random and prints it; with LIVE
  on it only deals, so you hear it and nothing is written.
- **White keys** pick a rudiment of the bank the knob is in (16 a bank, 11 banks). **Black keys** pick the R hand's
  track, and sound it; with **ENV** held, the L hand's.
- The view shows the rudiment's name, family, grid (16th or triplet) and length, the hands' tracks, and the sticking:
  hits 1-16 and 17-32 on the step grid, the R hand's brick above, the L hand's below, an accent white, a grace nicked,
  a rest a dash. A triplet rudiment prints onto the 16th grid as it is; give the part a triplet RATE on SEQ for the
  real feel.
- The settings are the pattern's, one set per drum machine, saved with the project in bytes X0X had spare
  (`dpart_t rsv[2]`, `pattern_t rsv[0..1]`): a project from stock X0X loads with the defaults. Printing is an edit
  like any other: HOME + REC undoes it.

### Build 3: the hands' dice, PACK, and the 303s

- **HANDS** page: PRB R and PRB L, each hand's probability (0-100 % in 16 steps). The dice roll hit by hit: live,
  the lane plays a hit only when its hand's dice say so; a print writes only the hits that won. 100 % is the plain
  sticking.
- **PACK** page: PACK (on: the part's pack decides the rudiment, pass by pass, instead of RUDMT), ORDER (CHAIN: the
  slots in order; SHUFF: a new order every lap through the pack), REPS (passes of the part each slot plays, 1-8),
  SLOTS (slots in use, 1-16). The page shows the 16 slots, the ones in use in the part's colour, the one playing
  marked white. **White key n** puts the knob's rudiment (RUDMT) into slot n, taking SLOTS up to n; **OCT-** deals the
  whole pack. The RUDIMENT page shows the slot's rudiment while PACK plays, with "PACK 3/8 CHAIN" under the sticking.
  Passes are counted from PLAY, across pattern changes, so a song walks the pack too.
- A pack belongs to the part for the whole project (one each for the 909, the 808, 303 A and 303 B, in the settings,
  so not undoable); PACK on/off, like every other knob here, is the pattern's.
- **RUDI on the 303s**: ARP on a 303 opens TB-3PO as before; its last three pages are RUDI's: RUDIMENT (RUDMT, L INT,
  RATE, LIVE), HANDS (PRB R, PRB L, ACCENT), PACK. The R hand plays the root note (the SCALE page's ROOT and OCTAVE),
  the L hand plays L INT from it (-12 .. +19 semitones, a fifth by default); an accented hit is a 303 accent, a grace
  note slides into the next step, a rest is a rest. LIVE replaces the line while it plays (nothing written; the
  303's roll draws the live line hollow in place of the written one); OCT+
  prints the line (replacing it); OCT- deals. 2X holds each note over its second step (a tie). The keys stay the
  303's keyboard, except on the PACK page, where the white keys fill slots.
- The 808 had RUDI from build 1 (one set of settings per kit); build 3 brings every knob above to both kits and both
  303s.

What RudimentSeq-FM1 (the Felucca fork) still has beyond this: Smart Prob scenes, feathering, 3X-4X, RUDI KEYS banks
on the black keys. LIVE is the base they sit on: which hit falls on which step is a pure function of the step, the
pass and the settings (`rudi_live`, `rudi_live_bass`), the sequencer asks the generator instead of the rows, and the
dice decide on top of that.

### Storage

`pattern_t` grew by 8 bytes in build 3 (`rudi[8]`: the hands' probabilities, the 303s' rudiment, flags, interval and
probabilities; `rsv[2]` holds the four PACK bits). A project saved before (stock X0X, builds 1 and 2) has the old raw
length in its stream header and is widened in place as it loads (`pattern_stream_widen`): everything kept, the new
bytes at their defaults; the next save writes the new form. The packs live in the settings object, which an older
project simply lacks (zeros: `rudi_pack_defaults`). The RAM for the wider patterns and their undo shadow came from
moving the UI's page table off `.bss` into the pool and trimming the undo pool by 1 KB (as X0X 0.11 itself did for
the 64-step project).

## Files

| What | Where |
| --- | --- |
| the table: 174 rudiments (generated by RudimentSeq's `tools/extract_rudiments.py`) | `firmware/src/seq/rudi_data.h` |
| the generator: settings in the pattern, PRINT, DEAL | `firmware/src/seq/rudi.{h,c}` |
| the view, pages, keys and actions | `firmware/src/app/ui.c` (search RUDI) |
| the kits' track names, exported for the knobs | `firmware/src/app/engine.{h,c}` (N909, N808) |
| a fresh pattern's rudiment | `firmware/src/seq/pattern.c` |
| the screen reader's words | `firmware/words.tsv` |
| the project's packs, and the stream widened as an older project loads | `firmware/src/app/x0x.h` (settings_t), `project.c` |
| tests: the table, the settings, every print mode, the dice, the pack, the 303, the widening | `tests/host/rudi_test.c` |
| the UI end to end: the drums, LIVE, the dice and PACK, the 303, a build-2 project loading | `tests/scenarios/rudi*.x0x`, `tests/fixtures/rudi_build2.x0b` |

## Building here

As BUILDING.md, plus: the host tools want a Python whose Pillow has libraqm (macOS's `python3` 3.9 does not):

```
PATH="$HOME/py312bin:$PATH" PYTHON=python3.12 tests/run_tests.sh   # py312bin: a symlink python3 -> python3.12
PATH="$HOME/py312bin:$PATH" PYTHON=python3.12 ./build.sh
```

The three engine-vs-reference tests (drum909, drum808, bass303) need the 9W9, 8W8 and schwung-303 checkouts beside
this tree; without them they fail and mean nothing. Everything else passes.

## Changes

- 2026-12-19, build 12 (the r0.2 release candidate): the boot screen's grey line and ABOUT say r0.2 (RUDI_VERSION,
  rudi.h). No other change: build 11 as Jem tested it ("that works well"), stamped. Image 536360 B, RAM and pool
  unchanged. r0.2 gathers builds 8-12 since r0.1: the sound dice, RUDI on the break, the hands L left / R right,
  the print fits the length and LIVE carries on, FIT. A project saved by r0.1 loads (its patterns are widened as
  they load, pattern_stream_widen); a project saved here does not load in r0.1 or stock X0X.
- 2026-12-18, build 11: FIT, THE SWITCH (Jem, testing build 10: keep it if the groove is not lost, but a switch on
  the RUDI pages rather than menu diving). rudi_cfg_t gained `fit`; rudi.h RX_NOFIT 14: bit k = part k's FIT off,
  stored inverted so every older pattern (and a fresh one: rudi_brk_defaults clears the byte) reads FIT on =
  build 10's way. print_kit / print_bass fit the length only with FIT on; live_carry returns 0 with FIT off, so
  LIVE starts the sticking over every bar (the one-bar feel of builds 3-9); the break's print is one bar either
  way, FIT governs its LIVE carry. ui.c: RD_FIT, the FIT knob (ON/OFF) third on the HANDS page of the drums and
  the break, fourth on the 303's (after ACCENT); draw_rudi's footer says FIT OFF; the ARP help line "PRB DICE,
  PACK, FIT OFF: 1 BAR" (six lines, the limit). Tests: rudi_test build 11 (defaults, the byte per part, the 808's
  roll at 2X printed in 16 with FIT off, LIVE restart / carry on the drums, a 303 and the break), rudifit.x0x
  (FIT off on the HANDS page: 16 steps, 8 hits, the footer; on again: 24). Guide: HANDS table and a FIT
  paragraph, PRINT, LIVE, quick reference; hands.png retaken. Image 536360 B (build 10: 536104), RAM
  98172/98304, pool 335384/344064. Storage: rudi[14] taken (15 spare); no size change.
- 2026-12-18, build 10: THE PRINT FITS THE LENGTH, LIVE CARRIES ON (after Jem's question on the 808's #6 Triple
  Stroke Roll at 2X: 5 R + 3 L, because 16 steps hold 8 hits at 2X and the sticking restarted at the bar).
  rudi_fit_len(hits, rate, len) (rudi.c): the rudiment's cycle = the fewest whole stickings whose hits land on
  whole steps (hits x m x N6 / 6); a print (print_kit, print_bass) sets the part's length to the smallest multiple
  of the cycle >= the length, else the largest <= NSTEPS (64); a length that divides, or a cycle over 64, leaves
  it (the print loops cut as before). The break's bar is fixed (print_brk unchanged). ui.c rudi_oct says the new
  length ("TPL ROL: PRINTED, 24 STEPS"; rudi_part_len). LIVE: hit_at gained a carry = laps x the hits a bar holds
  (rudi_hits_in(rate, len - start)) when no pack is on (live_carry), for the drums, the 303s and the break, so the
  roll goes on across bars; with PACK on each pass starts its slot's rudiment fresh as before. Host rig: `expect
  partlen`. Tests: rudi_test (fit cases, the roll's carry at 1X / 2X / with a pack; the older print counts updated
  for the grown lengths: 3X 8 hits in 24, 1.5X 16 in 24, the 303 at 4X 8 in 32, at 1.5X 24 in 36, a 3-step part
  grows to 8), scenario rudifit.x0x (the 808's roll at 2X: 24 steps, SD / RS whole, the header, undo back to 16,
  a paradiddle leaves 16). Guide: PRINT and LIVE sections. Image 536104 B (build 9b: 535528), RAM 98172/98304,
  pool 335384/344064. No storage change.
- 2026-12-18, build 9b (the hands swapped on the GUI, Jem's ask while testing build 9): on every RUDI page the
  L hand sits left and the R hand right, as a drummer sees them: RUDIMENT (RUDMT, L TRK / L SLC, R TRK / R SLC,
  LIVE), HANDS (PRB L, PRB R, [ACCENT]); the RUDI view's hands line reads "L: SD    R: BD" (break: "L: SLICE 2
  R: SLICE 1"; 303: "L: C3 (5TH)    R: C2"), its footer "PRB L n%  R n%", the ARP help card likewise. The stored
  bytes and the keys (black = the R hand, ENV + black = the L hand) are unchanged. Scenarios rudi3, rudibass,
  rudimig3, rudimig8 follow the new knob order; guide images rudiment.png, hands.png, break-rudiment.png retaken.
  Image 535528 B, RAM 98172/98304, pool 335384/344064.
- 2026-12-18, build 9: RUDI ON THE BREAK (rudi.h RUDI_NPARTS 5, RUDI_BRK 4). The break's hands are slices of
  loop A: rudi_cfg_t r_trk / l_trk hold 0-7 (defaults slice 1 and 2), kept in brkpart_t rsv[0] (the rudiment)
  and rsv[1] (R + 1 << 4 | L + 1, 0 = the defaults); LIVE and RATE + 1 in a new pattern byte rudi[RX_BRK 12],
  PRB R << 4 | PRB L in rudi[13], rudi[14-15] spare: pattern_t rudi[12] -> rudi[16], sizeof 540 -> 544. project.c
  gained PAT_OLD3 / RAW_LEN_OLD3 (builds 4-8); OLD1 and OLD2 moved to sizeof - 16 / - 8; rudi_pattern_widen gives
  a build 3-8 stream the break's defaults (rudi_brk_defaults). settings_t pack[5] (+20 B; load_settings takes a
  shorter payload as before). rudi_print on the break (print_brk): steps and pins cleared, then each hit of the
  sticking at the rate from step 1 within the bar switches its 16th on and pins the hand's slice (the dice roll
  per hit); no accents, ADD or START. rudi_live_brk: the slice (or -1 a rest) and the hand's probability per
  16th when LIVE is on; sequencer.c asks it for TRK_BRK and the sink gained a slice argument
  (brk(ctx, step16, bar, spb, enabled, slice); engine.c s_brk pins it ahead of the step's own pin; under LIVE the
  step bits are ignored and breaks_set_quiet counts LIVE as heard). ui.c: ARP on the BREAK opens V_GEN (the
  old "GEN: PICK 909, 808 OR A 303" warning is gone); pages RUDIMENT (RUDMT, R SLC, L SLC, LIVE), PRINT (RATE),
  HANDS, PACK; RUDI_P's fifth row (SLC_N "1".. "8"); rudi_page / draw_rudi / the ARP help know the break; black
  keys 1-8 (ENV: the L hand) pick slices, white keys rudiments, as on the drums; draw_break draws LIVE's hits
  hollow with their slice; list_rows (256 B) moved to X0X_POOL to pay for the patterns' 128 B. Host rig: `expect
  page`. Tests: rudi_test (round trip, print at 1X / 2X / a hand at 0, LIVE, widen 8 -> 9 with stale rsv bytes),
  scenarios rudibrk.x0x (print, slice keys, 2X, undo, LIVE heard with no step on, quiet when off) and
  rudimig8.x0x on tests/fixtures/rudi_build8.x0b (a build-8 project: a 909 print at 2X with PRB L 10 and LIVE,
  break steps 1-8 with pins, DICE 70 %: all kept, the break's RUDI at its defaults, saved and reloaded in the
  new form); rudi.x0x's break check now expects the RUDI pages. Image 535516 B (build 8: 533120), RAM
  98172/98304, pool 335384/344064.
- 2026-12-18, after build 8 (in the tree, not flashed): the DICE byte counts only as 0x80 | 0..100; anything else
  (0, an old brightness 1..8, 0xFF) reads as 50 (ui.c dice_depth). The host rig gained `expect dice` (the byte as
  saved); dice.x0x checks 128 at 0 % and 228 at 100 %. Jem's new-unit project of 2026-12-18 held 228 = 100 %.
- 2026-12-18, build 8: the SOUND DICE (ui.c, "RUDI: the sound dice"). On a 909, 808 or 303's sound (EDIT), SEL's
  list ends with a DICE section: DICE (how far, 0-100 %, kept in proj.set.dice, the old brightness byte, 0x80 | %;
  older projects read 50), DICE THIS TRACK (the drum track on screen), DICE THE SOUND (the kit, or the 303). Each
  sound pot moves toward a random value by DICE %, a switch takes a new position with that chance; Level, Pan,
  Rev, Dly, a 303's Tune and Volume and the kit voice never move. Pots change through the sound mirror and
  engine_set as a knob does, so undo takes a roll back whole and a save keeps it. The EDIT help card gained
  "LIST: DICE THE SOUND". Scenario tests/scenarios/dice.x0x (roll, kept mix, undo, 0 %, 100 % one track, a 303).
  Image 533120 B (build 7: 532072), RAM 98264/98304, pool 335000/344064, unchanged. No storage change (settings_t keeps its layout).
- 2026-12-16, build 7 (the r0.1 release candidate): the boot screen's grey line is the release (RUDI_VERSION "r0.1",
  rudi.h; the build number RUDI_BUILD stays in the tree and the package name), ABOUT says "RUDI r0.1 MEM n% CPU n%".
  Fix: builds 3-6 made ABOUT's text 46 characters, past ui.msg[28] (into msg_until, touched, the overlay byte) and
  run_action's t[44]; stock's is 25. The text is now at most 27 (a typedef next to ui asserts it at compile time).
  Image 532072 B, RAM and pool unchanged. No storage change.
- 2026-12-16, build 6: four more rates, 1.33X, 1.67X (thirds: gaps 1 1 2, 1 2 2), 2.5X, 3.5X (gaps 2 3, 3 4), from one
  rule (rudi.h: hit i on step (i * n) / 6, RUDI_RATE_N6); the knob runs 1X .. 4X ascending (RUDI_RATE_UI) while the
  stored ids keep build 4's order, the new ones after 4X, so a saved rate stays what it was. The boot screen's stamp is
  the RudimentSeq wordmark as the web app writes it, Rudiment in the logo's cyan, Seq in its yellow (FONT_M gained the
  lower case for it: tools/gen_font.py KEEP). ABOUT says "X0X 1.3.1 + RUDI BUILD 6 GPL-3". Jem's ghost-note report
  (2026-12-16) was TB-3PO's MUTATE (stock), not a bug. No storage change.
- 2026-12-15, build 5: LIVE's hits are hollow (ui.c draw_drum: the hands' rows; draw_303: the roll shows the live
  line, hollow, instead of the written one, a tie as two edges). Jem had cleared a part and still saw the hands' rows
  full: those were LIVE's. No storage change.
- 2026-12-14, build 4: RATE 1X / 1.5X / 2X / 3X / 4X on every part (rudi.h RUDI_RATE_*, rudi_rate_pos / rudi_rate_at; the 303 ties to the next hit; LIVE holds the same way). The rate is a byte a part in `pattern_t rudi[8..11]` (RX_RATE, RATE + 1; 0 = a build-3 pattern, read by its 2X flag), so pattern_t grew by 4 (540 bytes) and a build-3 stream (536 a pattern) widens in place as the build-2 one did (tests/fixtures/rudi_build3.x0b, scenario rudimig3). RAM 98264/98304, pool 335000/344064, image 527264 B. The host rig gained `knobval`.
- 2026-12-14, build 3 + splash: the boot screen (gfx.c draw_splash) shows a paradiddle in the hand colours, a framed RUDIMENTSEQ stamp and the RUDI build under X0X's name and machines; it holds three seconds (SPLASH_MS, a key or button ends it); ABOUT X0X names the RUDI build (RUDI_BUILD, rudi.h); the host rig's `splash` command draws it for a shot. Image 526632 B.
- 2026-12-11: RUDI, first build (PRINT / DEAL, the view, the keys). Image 519592 B (stock 1.3.1: 497984), RAM and
  pool unchanged. On the FM-1 mk2 (flash 27): prints and plays.
- 2026-12-11: build 2: LIVE (the hands' tracks from the generator, nothing written; the part page shows it; a deal
  is heard), the header says RUDI on a drum machine. Image 520272 B, RAM and pool unchanged.
- 2026-12-14: build 3: the hands' dice (HANDS page), PACK (the project's pack a part, CHAIN / SHUFF, REPS, SLOTS, the
  white keys fill it), RUDI on the 303s (TB-3PO's last three pages: the root and L INT as the hands, grace notes as
  slides, 2X as ties). pattern_t + 8 bytes, older streams widened as they load (a build-2 backup is the test's
  fixture). Image 526276 B, RAM 98120 of 98304 (the pages table moved to the pool), pool 334872 of 344064 (the undo
  pool 1 KB smaller).
