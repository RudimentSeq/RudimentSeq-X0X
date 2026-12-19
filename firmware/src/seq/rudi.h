/* SPDX-License-Identifier: GPL-3.0-only */
/* RUDI: RudimentSeq's rudiments (rudimentseq.com) in a groovebox. A rudiment is a sticking: a row of hits for the right
 * and the left hand (R L R R  L R L L ...), some accented, some grace notes, some rests. On the 909 and the 808 each
 * hand is a track (R: the snare, L: the rimshot, by default); on a 303 the R hand is the root note (the TB-3PO page's
 * ROOT and OCTAVE) and the L hand an interval above or below it (L INT), a grace note a slide into the next step.
 *
 * PRINT writes the sticking along the part's steps, looped to the part's length; LIVE plays it straight from the
 * generator instead of the steps (nothing written), so every knob turn is heard on the next step. Each hand has a
 * probability (PRB R, PRB L: the dice decide hit by hit, live and when printing), and PACK walks a chain of up to 16
 * rudiments, one every REPS passes of the part, in order (CHAIN) or shuffled afresh every lap (SHUFFLE).
 *
 * The settings live in the pattern (pattern.h), four parts (909, 808, 303 A, 303 B):
 *   dpart_t rsv[0]      the kit's rudiment; rsv[1] its two tracks (R + 1 high nibble, L + 1 low; 0 = the defaults)
 *   pattern_t rsv[kit]  the kit's flags (RUDI_F_*) and START in the high nibble
 *   pattern_t rsv[2]    bit part: PACK on
 *   pattern_t rudi[8]   RX_*: the hands' probabilities (a nibble each, 15 = always), and the 303s' rudiment, flags
 *                       (RUDI_BF_* in the low nibble, L INT in the high one) and probabilities
 * The packs are the project's, one a part (settings_t: rudi_pack_t), shared by its 32 patterns: a pattern says PACK
 * on, the part's pack says what plays. A project saved before RUDI (or before build 3) loads with the defaults.
 * Nothing here runs in the audio ISR but rudi_live / rudi_live_bass, pure functions of the step, the pass count and
 * the settings (integer math, a table lookup, a 16-swap shuffle); the dice (rudi_roll) are the sequencer's.
 *
 * Copyright (C) 2026 Jem (jem@rudimentseq.com), RudimentSeq. The table (rudi_data.h) is RudimentSeq's. */
#pragma once
#include <stdint.h>
#include "pattern.h"

typedef struct { int8_t hand; uint8_t accent; uint8_t grace; uint8_t roll; } rudi_hit_t;   /* hand: 0 R, 1 L, -1 rest */
typedef struct {
    int id;                           /* RudimentSeq's number (not the index: they are not contiguous) */
    const char *name;
    const char *sname;                /* <= 9 chars */
    uint8_t cat;                      /* rudi_cat_name */
    uint8_t triplet;                  /* 0 = 16ths (4 hits a beat), 1 = triplets (3 a beat) */
    uint8_t bpb;                      /* beats a pass */
    uint8_t nHits;
    const rudi_hit_t *hits;
} rudiment_t;

#define RUDI_VERSION "r0.2"           /* the splash and ABOUT: the release (the release page, README) */
#define RUDI_BUILD 12                  /* this fork's build (RUDIMENTSEQ.md Changes, the package name) */
#define RUDI_NUM 174
#define RUDI_BANK 16                  /* the white keys: a bank of 16 rudiments; RUDI_NBANKS banks */
#define RUDI_NBANKS ((RUDI_NUM + RUDI_BANK - 1) / RUDI_BANK)
#define RUDI_DEF_RUD 15               /* Single Paradiddle: what a fresh pattern prints */
#define RUDI_DEF_R 1                  /* SD, in both kits' key order */
#define RUDI_DEF_L 5                  /* RS */
#define RUDI_NPARTS 5                 /* 909, 808, 303 A, 303 B, BREAK (engine.h's PART_* order) */
#define RUDI_BRK 4                    /* the break: its hands are two slices of loop A (build 9) */
#define RUDI_DEF_BR 0                 /* the break's R hand: slice 1 */
#define RUDI_DEF_BL 1                 /* its L hand: slice 2 */
#define RUDI_PRB_MAX 15               /* a hand's probability: 0 never .. 15 always */

/* pattern_t rsv[kit]: a kit's flags */
#define RUDI_F_2X 0x01u               /* a hit every second step (1X: every step); build 4: rudi[RX_RATE] when set */
#define RUDI_F_NOACC 0x02u            /* the accents stay out of the accent row */
#define RUDI_F_ADD 0x04u              /* PRINT adds to the hands' rows (else it replaces them) */
#define RUDI_F_LIVE 0x08u             /* LIVE: the hands' tracks play the rudiment itself, not their rows (nothing written) */

/* pattern_t rudi[8] */
#define RX_PRB0 0                     /* kit 0: PRB R in the high nibble, PRB L in the low */
#define RX_PRB1 1                     /* kit 1 */
#define RX_BASS 2                     /* 303 b at RX_BASS + 3 b: rud, flags | L INT << 4, PRB R << 4 | PRB L */
#define RX_RATE 8                     /* build 4: part's RATE + 1 (RUDI_RATE_*); 0 = a build-3 pattern: by its 2X flag
                                       * (the 909, 808 and the 303s: the break keeps its rate in RX_BRK) */
#define RX_BRK 12                     /* build 9: the break: bit 0 LIVE, its RATE + 1 in the high nibble */
#define RX_BRK_PRB 13                 /* build 9: the break's PRB R << 4 | PRB L */
#define RX_NOFIT 14                   /* build 11: bit k = part k's FIT off (0 = on: the print grows the part, LIVE carries on) */
#define RX_N 16                       /* pattern_t rudi[RX_N] (15 spare) */
/* RATE: how the sticking falls on the steps: hit i on step (i * n) / 6, n sixths of a step a hit. 1X: a hit a step;
 * 1.5X: every one and a half (the gaps 1, 2, 1, 2 ..: a sticking over 4/4 in three-step feet); 2X, 3X, 4X: every
 * second, third, fourth step; build 6: 1.33X and 1.67X (gaps 1 1 2, 1 2 2: a triplet lilt over the 16th grid), 2.5X
 * and 3.5X (gaps 2 3, 3 4). The ids are the stored order (the rate byte): the build-6 rates come after 4X so a
 * saved 3X stays 3X; RUDI_RATE_UI is the knob's order, 1X .. 4X ascending. */
enum { RUDI_RATE_1X, RUDI_RATE_15X, RUDI_RATE_2X, RUDI_RATE_3X, RUDI_RATE_4X,
       RUDI_RATE_133X, RUDI_RATE_167X, RUDI_RATE_25X, RUDI_RATE_35X, RUDI_NRATES };
static const uint8_t RUDI_RATE_N6[RUDI_NRATES] = {6, 9, 12, 18, 24, 8, 10, 15, 21};          /* sixths a hit */
static const uint8_t RUDI_RATE_UI[RUDI_NRATES] = {RUDI_RATE_1X, RUDI_RATE_133X, RUDI_RATE_15X, RUDI_RATE_167X,
                                                  RUDI_RATE_2X, RUDI_RATE_25X, RUDI_RATE_3X, RUDI_RATE_35X, RUDI_RATE_4X};
/* the step (from the start) of hit i at that rate */
static inline int rudi_rate_pos(int rate, int i) { return (i * (int)RUDI_RATE_N6[rate % RUDI_NRATES]) / 6; }
/* the hits that land in `steps` steps at the rate (hit i sits on step i * N6 / 6, so i < 6 * steps / N6) */
static inline int rudi_hits_in(int rate, int steps)
{
    int n = RUDI_RATE_N6[rate % RUDI_NRATES];
    return steps <= 0 ? 0 : (6 * steps + n - 1) / n;
}
/* step s (from the start) at that rate: 0 and *hit = the hit there, else the steps since the hit before (held) */
static inline int rudi_rate_at(int rate, int s, int *hit)
{
    int n = RUDI_RATE_N6[rate % RUDI_NRATES], i = (6 * (s + 1) + n - 1) / n - 1;   /* the last hit on or before s */
    *hit = i;
    return s - (i * n) / 6;
}
/* the knob's position of a rate, and back */
static inline int rudi_rate_ui(int rate)
{
    int k;
    for (k = 0; k < RUDI_NRATES; k++)
        if (RUDI_RATE_UI[k] == rate)
            return k;
    return 0;
}
static inline int rudi_rate_st(int ui) { return RUDI_RATE_UI[ui % RUDI_NRATES]; }
#define RUDI_BF_LIVE 0x01u
#define RUDI_BF_NOACC 0x02u
#define RUDI_BF_2X 0x04u
#define RUDI_NINT 16                  /* L INT: RUDI_INT[], semitones from the R hand's note */
#define RUDI_DEF_INT 10               /* a fifth up */
extern const int8_t RUDI_INT[RUDI_NINT];

typedef struct {
    uint8_t rud;                      /* 0 .. RUDI_NUM - 1 */
    uint8_t r_trk, l_trk;             /* a kit: 0 .. NDRUM - 1; the break: the hands' slices of loop A, 0 .. 7 */
    uint8_t rate;                     /* RUDI_RATE_* */
    uint8_t accent;                   /* 1 = accents into the accent row / BS_ACCENT */
    uint8_t add;                      /* a kit: 1 = ADD, 0 = REPLACE */
    uint8_t start;                    /* a kit: the step the sticking starts on, 0 .. 15 */
    uint8_t live;                     /* 1 = LIVE */
    uint8_t prb_r, prb_l;             /* 0 .. RUDI_PRB_MAX */
    uint8_t pack;                     /* 1 = the part's pack decides the rudiment, pass by pass */
    uint8_t interval;                 /* a 303: the L hand's interval, RUDI_INT index */
    uint8_t fit;                      /* 1 = FIT (build 10's way): a print makes the part as long as the sticking needs,
                                       * LIVE carries the sticking on across the bars; 0 = one bar, cut at the bar */
} rudi_cfg_t;

/* a part's pack: the project's (settings_t), shared by its patterns */
#define RUDI_PACK 16
enum { RUDI_ORD_CHAIN, RUDI_ORD_SHUFFLE };
typedef struct {
    uint8_t slot[RUDI_PACK];          /* rudiments */
    uint8_t order;                    /* RUDI_ORD_* */
    uint8_t reps;                     /* passes of the part a slot plays, 1 .. 8 (0 reads as 1) */
    uint8_t len;                      /* slots in use, 1 .. 16; 0 = never set: rudi_pack_defaults */
    uint8_t rsv;
} rudi_pack_t;

/* what the generator plays on a step (rudi_live) */
typedef struct {
    uint32_t mask, hits;              /* bit v: the hands' tracks (their rows do not play); the one hitting now */
    uint8_t accent, grace;            /* the hit's */
    uint8_t hand;                     /* 0 R, 1 L */
    uint8_t prob;                     /* its hand's probability, 0 .. RUDI_PRB_MAX (RUDI_PRB_MAX: no dice) */
} rudi_step_t;

const rudiment_t *rudi_get(int idx);              /* the rudiment (idx taken modulo RUDI_NUM) */
const char *rudi_cat_name(int idx);
void rudi_cfg_get(const pattern_t *p, int part, rudi_cfg_t *c);
void rudi_cfg_set(pattern_t *p, int part, const rudi_cfg_t *c);
int rudi_is_bass(int part);
/* the break's LIVE flag straight from the pattern (the audio ISR: is the break heard with no step on?) */
static inline int rudi_brk_live(const pattern_t *p) { return (p->rudi[RX_BRK] & RUDI_BF_LIVE) != 0; }
/* the rudiment the part plays on pass `laps` (its pack's slot when PACK is on, else RUDMT); *slot: the slot, -1 none */
int rudi_now(const pattern_t *p, int part, uint32_t laps, const rudi_pack_t *packs, int *slot);
/* the sticking written along the part's steps as the settings say (a kit: the hands' rows and the accent row; a 303:
 * the line), the dice rolled with `entropy` when a hand's probability is under RUDI_PRB_MAX: hits written */
int rudi_print(pattern_t *p, int part, uint32_t entropy);
/* build 10: the part length a print of `hits` hits at the rate needs so the sticking (and the rate's placement) comes
 * round whole: the smallest multiple of the rudiment's cycle that is >= len, else the largest <= NSTEPS; len itself
 * when it already divides, or when even one cycle is longer than NSTEPS (the print then loops cut, as before) */
int rudi_fit_len(int hits, int rate, int len);
/* a rudiment drawn at random from any entropy (time, key presses): the next DEAL */
int rudi_deal(uint32_t entropy);
/* LIVE (the audio ISR, and the drum grid's preview): what the generator plays on step s of the kit's part on pass
 * `laps` (the part's wraps since PLAY). 0 when LIVE is off (the rows play as always). Else 1 and *o filled: hits is
 * 0 on a rest or between 2X steps. The same sticking PRINT writes; the caller rolls o->prob (rudi_roll) */
int rudi_live(const pattern_t *p, int kit, int s, uint32_t laps, const rudi_pack_t *packs, rudi_step_t *o);
/* the same for 303 b: the step the generator plays (G_REST, G_NOTE with BS_ACCENT / BS_SLIDE, G_TIE between 2X
 * steps) and its hand's probability. 0 when LIVE is off */
int rudi_live_bass(const pattern_t *p, int b, int s, uint32_t laps, const rudi_pack_t *packs, bstep_t *st, uint8_t *prob);
/* the same for the break (build 9): 0 when its LIVE is off (the steps and their pins play as always). Else 1 and
 * *slice = the slice (0-7) the sticking fires on 16th s, -1 a rest or a step between hits (the gate shuts); *prob its
 * hand's probability. The same chop PRINT writes into the steps and their pins */
int rudi_live_brk(const pattern_t *p, int s, uint32_t laps, const rudi_pack_t *packs, int *slice, uint8_t *prob);
/* the dice: 1 = the hit plays (prob of RUDI_PRB_MAX always, 0 never) */
static inline uint32_t rudi_rand(uint32_t *r)
{
    uint32_t x = *r ? *r : 0x9e3779b9u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return *r = x;
}
static inline int rudi_roll(unsigned prob, uint32_t *r)
{
    return prob >= RUDI_PRB_MAX || (prob && (rudi_rand(r) >> 8) % RUDI_PRB_MAX < prob);
}

void rudi_pack_defaults(rudi_pack_t *k);
int rudi_pack_len(const rudi_pack_t *k);          /* 1 .. 16 */
int rudi_pack_reps(const rudi_pack_t *k);         /* 1 .. 8 */
/* the slot pass `laps` plays: CHAIN in order, SHUFFLE in an order drawn afresh each lap (a pure function of the lap) */
int rudi_pack_slot(const rudi_pack_t *k, uint32_t laps);
void rudi_pack_deal(rudi_pack_t *k, uint32_t entropy);   /* every slot in use a random rudiment */
/* a fresh pattern's rudi[8] and rsv[2] (pattern_init, and a project widened from before build 3: pattern_stream_widen) */
void rudi_pattern_defaults(pattern_t *p);
void rudi_brk_defaults(pattern_t *p);             /* the break's part of them (build 9; a widened older stream) */
/* a pattern from a stream saved with `old` bytes a pattern, its new bytes zero (pattern_stream_widen): the bytes that
 * stream never had take their defaults */
void rudi_pattern_widen(pattern_t *p, uint32_t old);
