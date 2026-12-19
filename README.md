# RudimentSeq on X0X

[![License: GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue.svg)](LICENSE)

**X0X with drum rudiments.** This is a fork of [X0X](https://github.com/charlesvestal/fm1-x0x), Charles
Vestal's groovebox firmware for the M-VAVE FM-1, with RudimentSeq's 174 rudiments added to the 909, the 808
and both 303s. Everything X0X does is still here; X0X's own README follows below. What is new:

- **RUDI** on every instrument: press ARP on a drum machine (or go past TB-3PO's pages on a 303) and a
  rudiment's sticking becomes two tracks, right hand and left, printed into the steps or played **live** from
  the generator while the knobs change it.
- **RATE** from 1X to 4X in nine steps (1.33X, 1.5X, 1.67X, 2X, 2.5X, 3X, 3.5X): the same sticking stretched over
  the bar; a 303 holds its notes to the next hit.
- **Dice** per hand, a **PACK** of 16 rudiments per part that walks or shuffles pass by pass, accents, grace
  notes as 303 slides.
- **The print fits the length, LIVE carries on**: a rudiment that does not come round whole in the part (the
  twelve-hit Triple Stroke Roll in sixteen steps, a paradiddle at 1.5X) gets the room it needs: OCT+ makes
  the part the smallest multiple of its cycle, up to 64 steps, and says so; under LIVE the sticking carries
  on across the bars instead of starting over. **FIT** on the HANDS page switches it: off, the one-bar feel,
  cut at the bar.
- **RUDI on the break**: ARP on the BREAK opens its RUDI pages; the hands are two slices of loop A (R SLC,
  L SLC), OCT+ prints the sticking as the bar's 16ths with their slice pinned, LIVE plays the chop with
  nothing written. The dice, the packs and the rates work as on the drums.
- **Sound dice**: in a drum machine's or a 303's list (EDIT, then SEL), DICE THIS TRACK and DICE THE SOUND
  roll the sound pots at random, as far as DICE says; the mix, tuning and volume stay, and HOME + REC undoes
  a roll whole.

Read the **[RUDI guide](docs/RUDI-GUIDE.md)** (illustrated). The changes, build by build, are in
[RUDIMENTSEQ.md](RUDIMENTSEQ.md).

RudimentSeq began as a web app ([rudimentseq.com](https://rudimentseq.com)); this is its rudiment engine in
C, on X0X. The same engine runs on [Felucca](https://github.com/RudimentSeq/RudimentSeq-FM1) and in
[VCV Rack](https://github.com/RudimentSeq). Contact: jem@rudimentseq.com.

## Install

The FM-1 connects by USB; no extra hardware. Installing any firmware is at your own risk, as with X0X.

- Download the `.fwsc` package from [releases](https://github.com/RudimentSeq/RudimentSeq-X0X/releases) and
  check its md5 against the release notes. Current: r0.2 (2026-12-19), `rudimentseq-x0x-r0.2.fwsc`,
  md5 `51fd9ff0624fc97e5481c95a395aba0a`, tested on an FM-1 before release. A project saved by r0.1 loads in
  r0.2 (its patterns are widened as they load); a project saved by r0.2 does not load in r0.1.
- From this tree, with the FM-1 plugged in: `python3 tools/fm1_install.py PACKAGE.fwsc` (the same installer
  as X0X's; `--info` alone shows what is connected).
- Going back: X0X's own [web installer](https://charlesvestal.github.io/fm1-x0x/install/) puts stock X0X or
  M-VAVE's firmware back. A project saved here does not load in stock X0X (its patterns are wider), so back it
  up first with `tools/x0x_backup.py`.
- If the FM-1 will not start: hold OCT- and OCT+ for five seconds while switching on, then run
  `tools/fm1_rescue.py`, or use M-VAVE's updater.

## Licence

GPL-3.0-only, as X0X and Felucca. The modifications are Copyright (C) 2026 RudimentSeq; the notice of
modification is [RUDIMENTSEQ.md](RUDIMENTSEQ.md), the origins of everything else are in
[LICENSING.md](LICENSING.md). If you pass on a build of this, pass on the source with it.

---

# X0X for the M-VAVE FM-1

X0X turns the M-VAVE FM-1 into a groovebox: a **909**, an **808**, two **303s** with an acid line
generator, and a **breakbeat player**, all playing at once. Each part can play its own pattern,
you can string patterns into a song, and you can record knob moves. Everything runs in stereo,
with a shared reverb and tape delay and a punchy master compressor. Over USB, the FM-1 is both a
MIDI device and an audio input, with no driver needed.

The factory sound is set up for big beat, so it should make noise the moment you press PLAY.

[![X0X running on the FM-1 (watch on YouTube)](https://img.youtube.com/vi/cZLYrZaLDUk/maxresdefault.jpg)](https://www.youtube.com/watch?v=cZLYrZaLDUk)

- **Try it in your browser** (no FM-1 needed): <https://charlesvestal.github.io/fm1-x0x/emu/>
- **Install it** (Chrome or Edge, with the FM-1 plugged in): <https://charlesvestal.github.io/fm1-x0x/install/>
- **Read the manual**: <https://charlesvestal.github.io/fm1-x0x/manual/>
- **Download the firmware file**: [releases](https://github.com/charlesvestal/fm1-x0x/releases)

> **X0X is in beta.** It's solid for everyday playing, but a very busy pattern can push the FM-1
> to its limit. When that happens, X0X trades a little sound quality to keep playing rather than
> drop out. Installing it is at your own risk, though it's hard to get stuck: the web installer
> can put M-VAVE's firmware back, an FM-1 that keeps crashing starts in a safe mode, and the
> manual's Troubleshooting section covers the rest.

## What's inside

| Part | What it is | Based on |
|---|---|---|
| 909 | 11 voices: modelled kick, snare, toms, rim and clap, with sampled hats and cymbals | [9W9](https://github.com/athousanddetails/schwung-9W9) (samples from ER-99) |
| 808 | 11 tracks, including the 808's tom/conga, rim/claves and clap/maracas switches | [8W8](https://github.com/athousanddetails/schwung-8W8) |
| 303 A and B | Open303 with Devilfish-style ranges, each with a TB-3PO line generator | [schwung-303](https://github.com/charlesvestal/schwung-303), [schwung-tb3po](https://github.com/charlesvestal/schwung-tb3po) |
| Break | A loop cut into eight slices and rearranged as it plays | [BB Gen](https://github.com/mestela/schwung-breakbeat) |

Each part has its own step length (up to 64 steps) and rate, so parts can drift against each
other. Pattern changes wait for the end of the bar, and patterns can be chained.

X0X is a fork of [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton
Instruments). It keeps Felucca's foundations (the hardware layer, USB, the update loader, the web
installer and the storage) and replaces the instrument on top.

## Your own breaks

X0X doesn't ship with any recorded breaks, only two loops played by its own 909. You can load
your own into the FM-1's three sample slots, which hold about nine one-bar loops in total.
The [break loops page](https://charlesvestal.github.io/fm1-x0x/breaks/) does it from Chrome or
Edge (drop the files, press Upload); from the command line:

```
tools/upload_breaks.py --bars amen.wav think.wav ...   # take one bar of each and upload them
tools/upload_breaks.py --dry-run OUTDIR ...            # see what fits, without the FM-1
```

Recorded breaks belong to whoever made them and aren't covered by this project's licence.

## Building and testing

[BUILDING.md](BUILDING.md) explains the toolchain. In short:

```
tests/run_tests.sh      # the maths, the sequencer, every engine against its original, the app in a simulator
./build.sh              # build/x0x.fwsc
```

`host/x0x_host` runs the whole app on a computer from a script (`tests/scenarios/*.x0x`). Button
presses, keys, knob turns and MIDI go in; audio and screenshots come out. That's how most of
X0X is tested before it reaches the FM-1.

## Licence and credits

X0X is GPL-3.0-only, like Felucca, 9W9, 8W8 and schwung-tb3po. Open303 (by Robin Schmidt) is
MIT. BB Gen is ported from mestela's schwung-breakbeat with the author's permission. The 909's
hi-hat, ride and crash samples come from ER-99 (Matthew Cieplak, GPL-3.0). The fonts are Barlow
Semi Condensed and Terminus (SIL OFL 1.1).

The second core follows what keremimo's [Melodee](https://github.com/keremimo/melodee) found on the
device (how to start it, the jobs done kept in a register), with zednaked's
[Jangada](https://github.com/zednaked/jangada) measurements and mailbox layout.

The 303's render in passes, the 909's sample voices past their end and the 808's metal bank by
blocks are after [Optimist](https://github.com/w0ts/optimist) (henri), a fork of X0X: the same
sound, bit for bit, for less of the CPU.

Felucca's own assets that aren't under its GPL (the icon set, the panel photo and the Hügelton
drum pack) aren't part of this fork.

M-VAVE and FM-1 are trademarks of their owners. TR-808, TR-909 and TB-303 are Roland trademarks,
used here only to describe what the parts are modelled on. X0X isn't affiliated with or endorsed
by M-VAVE, Roland or Hügelton Instruments.
