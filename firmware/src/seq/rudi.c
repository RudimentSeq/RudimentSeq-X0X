/* SPDX-License-Identifier: GPL-3.0-only */
/* RUDI: RudimentSeq's rudiments into a drum machine's steps. See rudi.h.
 * Copyright (C) 2026 Jem (jem@rudimentseq.com), RudimentSeq. */
#include "rudi.h"
#include "rudi_data.h"

const rudiment_t *rudi_get(int idx) { return &RUDIMENTS[(unsigned)idx % RUDI_NUM]; }

const char *rudi_cat_name(int idx)
{
    unsigned c = RUDIMENTS[(unsigned)idx % RUDI_NUM].cat;
    return c < NUM_CATS ? CATS[c] : "";
}

void rudi_cfg_get(const pattern_t *p, int kit, rudi_cfg_t *c)
{
    const dpart_t *d = &p->drum[kit];
    unsigned t = d->rsv[1], f = p->rsv[kit & 1];
    c->rud = (uint8_t)(d->rsv[0] % RUDI_NUM);
    if (t) {                                           /* R + 1 in the high nibble, L + 1 in the low: 0 = the defaults */
        c->r_trk = (uint8_t)(((t >> 4) - 1u) % NDRUM);
        c->l_trk = (uint8_t)(((t & 15u) - 1u) % NDRUM);
    } else {
        c->r_trk = RUDI_DEF_R;
        c->l_trk = RUDI_DEF_L;
    }
    c->rate2x = (f & RUDI_F_2X) != 0;
    c->accent = (f & RUDI_F_NOACC) == 0;
    c->add = (f & RUDI_F_ADD) != 0;
    c->start = (uint8_t)(f >> 4);                      /* the high nibble: 0 .. 15 */
}

void rudi_cfg_set(pattern_t *p, int kit, const rudi_cfg_t *c)
{
    dpart_t *d = &p->drum[kit];
    unsigned f = 0;
    d->rsv[0] = (uint8_t)(c->rud % RUDI_NUM);
    d->rsv[1] = (uint8_t)(((c->r_trk % NDRUM) + 1u) << 4 | ((c->l_trk % NDRUM) + 1u));
    if (c->rate2x)
        f |= RUDI_F_2X;
    if (!c->accent)
        f |= RUDI_F_NOACC;
    if (c->add)
        f |= RUDI_F_ADD;
    f |= (unsigned)(c->start & 15u) << 4;
    p->rsv[kit & 1] = (uint8_t)f;
}

static void row_clear(uint32_t *m)
{
    int k;
    for (k = 0; k < NSW; k++)
        m[k] = 0;
}

int rudi_print(pattern_t *p, int kit)
{
    rudi_cfg_t c;
    dpart_t *d = &p->drum[kit];
    const rudiment_t *rd;
    int len = d->len, step, s, i, n = 0;
    rudi_cfg_get(p, kit, &c);
    rd = &RUDIMENTS[c.rud];
    if (len < 1 || len > NSTEPS || rd->nHits < 1)
        return 0;
    step = c.rate2x ? 2 : 1;
    if (!c.add) {
        row_clear(d->hit[c.r_trk]);
        if (c.l_trk != c.r_trk)
            row_clear(d->hit[c.l_trk]);
    }
    for (i = 0, s = c.start; s < len; i++, s += step) {    /* the sticking from START, looped to the part's length */
        const rudi_hit_t *h = &rd->hits[i % rd->nHits];
        if (h->hand < 0)
            continue;                                      /* a rest */
        sm_set(d->hit[h->hand ? c.l_trk : c.r_trk], s);
        if (c.accent && h->accent)
            sm_set(d->accent, s);
        n++;
    }
    return n;
}

int rudi_deal(uint32_t entropy)
{
    uint32_t x = entropy * 2654435761u + 0x9e3779b9u;    /* a hash of the moment: xorshift once more */
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return (int)((x >> 8) % RUDI_NUM);
}
