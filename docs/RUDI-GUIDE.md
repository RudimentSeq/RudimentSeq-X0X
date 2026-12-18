# RudimentSeq on X0X: the guide

X0X is Charles Vestal's groovebox firmware for the M-VAVE FM-1: a 909, an 808, two 303s and a break player.
This fork adds **RUDI**, RudimentSeq's drum rudiments, to all four instruments. Everything X0X does is still
there; the [X0X manual](MANUAL.md) covers it. This guide covers what is new.

![The boot screen: a paradiddle in the hand colours, X0X, the parts, the RudimentSeq wordmark and the release](img/rudi/splash.png)

## What a rudiment does here

A rudiment is a sticking: a row of hits for the right and the left hand. R L R R  L R L L is a single
paradiddle. Some hits are accented, some are grace notes, some are rests. There are 174 of them in 11 banks,
from the 40 standard rudiments to RudimentSeq's extended set, in 16ths or triplets.

On a drum machine each hand becomes a track: the right hand on the snare, the left on the rim shot, to start.
On a 303 the right hand plays the root note and the left hand an interval above or below it. The sticking is
either **printed** into the steps, where you can edit it like any X0X pattern, or played **live** from the
generator, where it is never written and the knobs change it while it plays.

## Finding RUDI

Select the 909 or the 808 with the ALGORITHM knob and press **ARP**. On a drum machine ARP opens the rudiment
generator, the way it opens TB-3PO on a 303. Press ARP again for the next page: RUDIMENT, PRINT, HANDS, PACK.
On a 303, ARP opens TB-3PO as before, and its last three pages are RUDI's.

The header says RUDI while you are on these pages. Hold any button for a moment and the screen explains it.

## The RUDIMENT page

![The RUDIMENT page: Single Paradiddle, its family, grid and hit count, the hands' tracks, and the sticking on the step grid](img/rudi/rudiment.png)

The view shows the rudiment's name and number, its family, its grid (16th or triplet) and how many hits it
has, then the two hands' tracks, then the sticking on the step grid: hits 1 to 16 on the upper row, 17 to 32
below. The right hand's brick sits above the line, the left hand's below. An accent is white, a grace note is
nicked, a rest is a dash.

| Knob | What it does |
|---|---|
| RUDMT | The rudiment, 1 to 174. |
| L TRK | The left hand's track. |
| R TRK | The right hand's track (the hands sit as a drummer sees them: L left, R right). |
| LIVE | On: the hands play from the generator while PLAY runs. See below. |

**Keys on this page.** The white keys pick a rudiment of the current bank, 16 a bank. The black keys pick the
right hand's track, and sound it; hold ENV and a black key picks the left hand's. The footer reminds you.

**OCT+** prints the rudiment into the part. **OCT-** deals one at random and prints it.

![After OCT+: the header says SGL PDL: PRINTED](img/rudi/printed.png)

Press **SEQ** to see the result on the part page. The snare and the rim shot now carry the paradiddle, looped
to the part's length, and you can edit the steps like any pattern.

![The part page after a print: the paradiddle on SD and RS as solid steps](img/rudi/part-printed.png)

Printing is an edit like any other: hold HOME and press REC to undo it.

## LIVE

Turn **LIVE** on and the two hand tracks stop reading their steps. While PLAY runs they play the rudiment
straight from the generator, pass by pass, and nothing is written. Every knob on the RUDI pages changes what
you hear at once, which is where the fun is: change the rudiment, the rate or the hands while it plays.

![The part page with LIVE on: the hands' rows show the generator's hits as hollow bricks, their names in white](img/rudi/part-live.png)

On the part page the hands' rows show what the generator is about to play. Their names turn white and the
hits are hollow. A solid brick is always a written step, a hollow one is always LIVE's. The other tracks play
their steps as usual, so a kick and hats underneath are yours to program.

With LIVE on, **OCT-** deals a new rudiment and you hear it at once; nothing is printed. OCT+ still prints.

![After a deal with LIVE on: Congas Samba 1, heard, not written](img/rudi/dealt.png)

A rudiment that does not divide the part, say the twelve-hit Triple Stroke Roll in sixteen steps, carries on
across the bars under LIVE instead of starting over at step 1, so the roll stays a roll. (With PACK on each
pass starts its rudiment fresh, as a pack means it to.) FIT on the HANDS page turns this off: with FIT off
the sticking starts over at every bar, the one-bar feel.

LIVE is saved with the pattern. To hear a printed part again, turn LIVE off. To empty a part, hold SAVE and
press REC, then SEL to confirm.

## The PRINT page

![The PRINT page at 1.5X: the sticking walks in three-step feet over the bar](img/rudi/print-15x.png)

![The PRINT page at 2.5X: the gaps 2, 3, 2, 3](img/rudi/print-25x.png)

| Knob | What it does |
|---|---|
| RATE | 1X: a hit a step. 1.5X: a hit every one and a half steps, the gaps 1, 2, 1, 2. 2X, 3X, 4X: a hit every second, third, fourth step. 2.5X and 3.5X: the gaps 2, 3 and 3, 4. 1.33X and 1.67X: the gaps 1, 1, 2 and 1, 2, 2, a triplet lilt over the 16th grid. Nine rates, 1X to 4X. |
| ACCENT | On: accented hits go into the accent row too. With LIVE, an accented hit plays at full velocity. |
| MODE | REPL: the hands' rows are replaced. ADD: the hits are added to what is there. |
| START | The step the sticking starts on, 1 to 16. |

RATE is the knob to play with. The same sticking at 1.5X lands in places a 16-step grid never puts anything,
and 2.5X comes round only every five bars. A triplet rudiment prints onto the 16th grid as it is; give the
part a triplet RATE on SEQ for the real feel.

**The print sets the length.** A sticking that does not come round whole in the part gets the room it needs:
the print makes the part the smallest multiple of the rudiment's cycle that is at least as long as it was,
up to 64 steps, and the header says so ("TPL ROL: PRINTED, 24 STEPS"). The Triple Stroke Roll, twelve hits,
at 2X in a 16-step part makes it 24 steps and prints R R R L L L R R R L L L whole; a paradiddle at 1.5X
makes it 24, at 3X 24, at 1.33X 32. When a part already divides, nothing changes. When even one cycle is
longer than 64 steps the print loops cut, as before. Undo (HOME + REC) takes the length back with the print.
The break is one bar of sixteen: there the sticking is cut at the bar. With FIT off (HANDS page) a print
stays within the length as it did before build 10: the Triple Stroke Roll at 2X in 16 steps prints its first
eight hits, R R R L L L R R.

## The HANDS page

![The HANDS page: PRB L 60 %, PRB R 100 %, FIT ON](img/rudi/hands.png)

| Knob | What it does |
|---|---|
| PRB L | The left hand's probability, 0 to 100 %. |
| PRB R | The right hand's probability. |
| FIT | ON: a print makes the part as long as the sticking needs, and LIVE carries the sticking on across the bars. OFF: one bar; the print stays within the length and LIVE starts the sticking over at every bar line. |
| ACCENT | On a 303: accents on or off (the drums have it on PRINT). |

The dice roll hit by hit. Live, a hand plays a hit only when its dice say so; a print writes only the hits
that won. 100 % is the plain sticking. Thin out one hand and the groove opens up.

**FIT** is the switch between the two feels, saved with the pattern, part by part, on by default. A rudiment
that does not come round whole in a bar, say a paradiddle at 1.33X (twelve hits in sixteen steps), is a
different groove either way: with FIT on it comes round every two bars, whole; with FIT off the bar cuts it
and the sticking starts over at step 1, a lopsided one-bar loop that can be the better one. Turn it while
LIVE plays and hear the difference at once; the footer says FIT OFF while it is off.

## The PACK page

![The PACK page: PACK ON, slots 1 to 4 filled with Congas Samba 1, the one playing marked white](img/rudi/pack.png)

A pack is a list of up to 16 rudiments the part walks through, pass by pass. Each part has one for the whole
project.

| Knob | What it does |
|---|---|
| PACK | On: the pack decides the rudiment, pass by pass, instead of RUDMT. |
| ORDER | CHAIN: the slots in order. SHUFF: a new order every lap through the pack. |
| REPS | Passes of the part each slot plays, 1 to 8. |
| SLOTS | Slots in use, 1 to 16. |

**White key n** puts the knob's rudiment into slot n, and takes SLOTS up to n if it was lower. **OCT-** deals
the whole pack. While PACK plays, the RUDIMENT page shows the slot's rudiment with "PACK 3/8 CHAIN" under the
sticking. Passes are counted from PLAY, across pattern changes, so a song walks the pack too.

## RUDI on the 303s

![The 303's RUDIMENT page: R plays A1, L plays E2 (+7)](img/rudi/303-rudiment.png)

Press ARP on a 303 and go past TB-3PO's two pages. The RUDIMENT page has RUDMT, L INT, RATE and LIVE; then
HANDS and PACK as on the drums.

The right hand plays the root note, set by ROOT and OCTAVE on TB-3PO's SCALE page. The left hand plays
**L INT** from it, -12 to +19 semitones, a fifth up by default. An accented hit is a 303 accent, a grace note
slides into the next step, a rest is a rest. Above 1X a note holds to the next hit: a 303 at 3X plays long,
singing notes, and a slow turn of RATE while it plays is a jam in itself.

![LIVE on at 3X](img/rudi/303-live-3x.png)

LIVE replaces the line while it plays and writes nothing. The roll shows the live line hollow, a held note as
two edge lines across the gap.

![The 303 roll with LIVE on at 3X: hollow notes, held across the gaps](img/rudi/303-roll-3x.png)

OCT+ prints the line, replacing it. OCT- deals. The keys stay the 303's keyboard on these pages, except on
PACK, where the white keys fill slots.

## RUDI on the break

![The break's RUDIMENT page: Single Paradiddle, R: SLICE 1, L: SLICE 2](img/rudi/break-rudiment.png)

The BREAK part plays a loop in eight slices. From build 9 a rudiment can chop it: press **ARP** on the
BREAK and its RUDI pages open. The hands are not tracks here but slices of loop A: **L SLC** and **R SLC**
pick which slice each hand plays (1 to 8; the black keys 1 to 8 set the R hand's, **ENV** + a black key the
L hand's). The rest reads as on the drums: the rudiment, RATE, PRB R / PRB L, PACK.

![The part page after a print: every 16th on, the hands' slices pinned on them](img/rudi/break-printed.png)

**OCT+** prints: the sticking becomes the bar's 16 steps, each hit switching its 16th on with the hand's slice
pinned to it, the steps between hits off. Single Paradiddle at 1X turns every 16th on with slices
1 2 1 1 2 1 2 2 twice over; at 2X every other 16th sounds, so the loop breathes between hits. A print
replaces the break's steps and pins (HOME + REC undoes it). The break has no accents, no ADD and no START:
a print always starts at step 1 and fills the bar.

![LIVE on the break: the hits drawn hollow, with their slice](img/rudi/break-live.png)

**LIVE** plays the chop from the generator with nothing written, hollow on the part page, and the break
sounds under LIVE even with none of its steps on. PRB R / PRB L and PACK work as elsewhere: a hand's dice
skips its hits, a pack walks through its rudiments bar by bar. Loop B and the break's own settings (B CHANCE,
PITCH, REV, HALF, STUT) are untouched: the rudiment only says which slice of A plays on which 16th.

## The sound dice

![The 909's list after a roll: the header says 909 DICED 50 %, the DICE section at the end of the list](img/rudi/dice.png)

The drum machines and the 303s are faithful clones, and a clone has the original's few knobs. The dice turn
those knobs for you. Press **EDIT** on a 909, an 808 or a 303, then **SEL**: the part's list ends with a
section called DICE.

| Row | What it does |
|---|---|
| DICE | How far a roll goes, 0 to 100 %. Saved with the project. |
| DICE THIS TRACK | Rolls the drum track on screen (BD, SD, the hat you picked with a black key). |
| DICE THE SOUND | Rolls every track of the kit, or the whole 303. |

A roll moves each sound pot toward a value drawn at random, by the DICE amount: at 100 % the pot lands on
the random value, at 20 % it is nudged a fifth of the way there. Switches (DIST, the 808's SOUND, the 303's
WAVE and DRVTYP) take a new position with that chance. The mix is never touched: LEVEL, PAN, REV and DLY
stay where you set them, and so do a 303's TUNE and VOLUME, so a roll changes the sound and not the
balance or the key. The kit's ACCENT stays too.

![The 303 A's list after a roll at 100 %: VOLUME still 110, DRVTYP and ACCDEC rolled, the TONE page below shows the new cutoff, resonance, envelope and decay](img/rudi/dice-303.png)

The header says what was rolled ("BD DICED 100%", "303A DICED 50%"). Roll again for another throw; **HOME +
REC** undoes a roll whole, as any edit, and HOME + PLAY brings it back. A good way in: DICE at 30 % on a
kit you like, DICE THE SOUND until something catches your ear, then turn DICE up and roll one track at a
time. At 100 % the 808 can land on any of its seven distortions, which is where the surprises are.

## Quick reference

| Do this | To get |
|---|---|
| ARP on a drum machine | The RUDI pages. Again: the next page. |
| ARP on a 303, past TB-3PO's two pages | The 303's RUDI pages. |
| ARP on the BREAK | The break's RUDI pages: the hands are slices of loop A. |
| White key (RUDIMENT page) | A rudiment of the bank. |
| Black key / ENV + black key (drums) | The R / L hand's track. |
| Black key 1-8 / ENV + black key (break) | The R / L hand's slice. |
| OCT+ | Print the rudiment. |
| OCT- | Deal one at random (LIVE on: heard only). On PACK: deal the pack. |
| LIVE on | The hands play from the generator, nothing written, hollow on the part page. |
| FIT (HANDS page) | ON: the print grows the part to fit the sticking, LIVE carries it on across bars. OFF: one bar, cut at the bar. |
| White key (PACK page) | Fill that slot with the knob's rudiment. |
| HOME + REC | Undo a print, a clear, anything. |
| SAVE + REC, then SEL | Clear the selected part in this pattern. |
| EDIT, then SEL: DICE THIS TRACK / DICE THE SOUND | Roll the sound pots at random, by DICE %; the mix stays. |

Everything on these pages is saved with the pattern, the packs and the DICE amount with the project. A project from stock X0X
loads here with RUDI off everywhere. The other way round does not work: this fork's patterns are a few
bytes wider, so back your project up (tools/x0x_backup.py) before going back to stock X0X.
