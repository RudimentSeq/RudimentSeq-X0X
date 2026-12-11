/* SPDX-License-Identifier: GPL-3.0-only */
/* RUDI: RudimentSeq's rudiments (rudimentseq.com) printed into a drum machine's steps. A rudiment is a
 * sticking: a row of hits for the right and the left hand (R L R R  L R L L ...), some accented, some
 * grace notes, some rests. Here each hand is a track of the 909 or the 808 (R: the snare, L: the
 * rimshot, by default), and PRINT writes the sticking along the part's steps, looping it to the part's
 * length: the hands' rows (replaced, or added to) and the accented hits into the accent row.
 *
 * The settings live in the pattern (pattern.h): a kit's dpart_t rsv[0] is the rudiment, rsv[1] the two
 * tracks (R + 1 in the high nibble, L + 1 in the low one; 0 = the defaults), and pattern_t rsv[kit]
 * the flags below. A project saved before RUDI has zeros there: the first rudiment, the default tracks,
 * 1X, accents on, REPLACE. Nothing here runs in the audio ISR: PRINT is a main-loop edit, as a key is.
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

#define RUDI_NUM 174
#define RUDI_BANK 16                  /* the white keys: a bank of 16 rudiments; RUDI_NBANKS banks */
#define RUDI_NBANKS ((RUDI_NUM + RUDI_BANK - 1) / RUDI_BANK)
#define RUDI_DEF_RUD 15               /* Single Paradiddle: what a fresh pattern prints */
#define RUDI_DEF_R 1                  /* SD, in both kits' key order */
#define RUDI_DEF_L 5                  /* RS */

/* pattern_t rsv[kit]: the flags */
#define RUDI_F_2X 0x01u               /* a hit every second step (1X: every step) */
#define RUDI_F_NOACC 0x02u            /* the accents stay out of the accent row */
#define RUDI_F_ADD 0x04u              /* PRINT adds to the hands' rows (else it replaces them) */
#define RUDI_F_LIVE 0x08u             /* LIVE: the hands' tracks play the rudiment itself, not their rows (nothing written) */

typedef struct {
    uint8_t rud;                      /* 0 .. RUDI_NUM - 1 */
    uint8_t r_trk, l_trk;             /* 0 .. NDRUM - 1 */
    uint8_t rate2x;                   /* 0 = 1X, 1 = 2X */
    uint8_t accent;                   /* 1 = accents into the accent row */
    uint8_t add;                      /* 1 = ADD, 0 = REPLACE */
    uint8_t start;                    /* the step the sticking starts on, 0 .. 15 */
    uint8_t live;                     /* 1 = LIVE */
} rudi_cfg_t;

const rudiment_t *rudi_get(int idx);              /* the rudiment (idx taken modulo RUDI_NUM) */
const char *rudi_cat_name(int idx);
void rudi_cfg_get(const pattern_t *p, int kit, rudi_cfg_t *c);
void rudi_cfg_set(pattern_t *p, int kit, const rudi_cfg_t *c);
/* the sticking written along the part's steps as the settings say: hits written (0: nothing to write) */
int rudi_print(pattern_t *p, int kit);
/* a rudiment drawn at random from any entropy (time, key presses): the next DEAL */
int rudi_deal(uint32_t entropy);
/* LIVE (the audio ISR, and the drum grid's preview): what the generator plays on step s of the kit's part. 0 when LIVE
 * is off (the rows play as always). Else 1, with bit v of *mask set for the hands' tracks (their rows do not play), bit
 * v of *hits for the one that hits on this step (none: a rest, or between 2X steps), and *accent 1 if that hit is
 * accented (ACCENT on). Integer math and a table lookup: the same sticking PRINT writes */
int rudi_live(const pattern_t *p, int kit, int s, uint32_t *mask, uint32_t *hits, int *accent);
