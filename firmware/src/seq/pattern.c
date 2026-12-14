/* SPDX-License-Identifier: GPL-3.0-only */
/* X0X pattern defaults. */
#include "pattern.h"
#include "tb3po.h"
#include "rudi.h"

static const uint8_t BRK_DEFAULTS[BRK_NSET] = {
    25, 60, 20, 50,                   /* complexity, anchor, roll, fill */
    10, 0, 5, 0,                      /* retrig 2x 3x 4x 8x */
    2, 0, 2, 2,                       /* phrase 4 bars, B chance 0, A length 1 bar, B length 1 bar */
};

void pattern_init(pattern_t *p, uint32_t seed_a, uint32_t seed_b)
{
    uint32_t i, b;
    uint8_t *z = (uint8_t *)p;
    for (i = 0; i < sizeof *p; i++)
        z[i] = 0;
    for (i = 0; i < NKIT; i++) {
        p->drum[i].len = 16;
        p->drum[i].rate = RATE_16;
        p->drum[i].rsv[0] = RUDI_DEF_RUD;   /* RUDI: the rudiment a fresh pattern prints (its tracks: rsv[1] 0 = the defaults) */
    }
    rudi_pattern_defaults(p);             /* RUDI: the hands' probabilities, the 303s' settings */
    for (b = 0; b < NBASS; b++) {
        bpart_t *bp = &p->bass[b];
        bp->len = 16;
        bp->rate = RATE_16;
        bp->dir = DIR_FWD;
        bp->transpose = 24;
        tb3po_defaults(&bp->gen, b ? seed_b : seed_a);
        if (b)
            bp->gen.base_oct = 2;     /* 303 B sits an octave above A by default */
        for (i = 0; i < NSTEPS; i++) {
            bp->step[i].note = (uint8_t)(12 * (bp->gen.base_oct + 1) + bp->gen.root);
            bp->step[i].flags = G_REST;
        }
    }
    p->brk.steps = 0;                 /* the break is silent until switched on */
    for (i = 0; i < BRK_NSET; i++)
        p->brk.set[i] = BRK_DEFAULTS[i];
    p->brk.slot_a = 0;                /* the built-in bank's first two: the groove, and the fill for B */
    p->brk.slot_b = 1;
}

void pattern_stream_widen(uint8_t *raw, uint32_t old, uint32_t arr_len)
{
    uint32_t nw = (uint32_t)sizeof(pattern_t), i, b;
    uint8_t *src = raw + (uint32_t)NPAT * old, *dst = raw + (uint32_t)NPAT * nw;
    if (old >= nw)
        return;
    for (b = arr_len; b-- > 0;)                   /* upward, so from the end: the two ranges overlap */
        dst[b] = src[b];
    for (i = NPAT; i-- > 0;) {
        uint8_t *s = raw + i * old, *d = raw + i * nw;
        for (b = old; b-- > 0;)
            d[b] = s[b];
        for (b = old; b < nw; b++)
            d[b] = 0;
        rudi_pattern_widen((pattern_t *)d, old);
    }
}
