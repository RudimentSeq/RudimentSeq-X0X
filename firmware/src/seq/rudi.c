/* SPDX-License-Identifier: GPL-3.0-only */
/* RUDI: RudimentSeq's rudiments in a groovebox. See rudi.h.
 * Copyright (C) 2026 Jem (jem@rudimentseq.com), RudimentSeq. */
#include "rudi.h"
#include "rudi_data.h"

const int8_t RUDI_INT[RUDI_NINT] = {-12, -7, -5, -3, -2, 0, 2, 3, 4, 5, 7, 9, 10, 12, 15, 19};

const rudiment_t *rudi_get(int idx) { return &RUDIMENTS[(unsigned)idx % RUDI_NUM]; }

const char *rudi_cat_name(int idx)
{
    unsigned c = RUDIMENTS[(unsigned)idx % RUDI_NUM].cat;
    return c < NUM_CATS ? CATS[c] : "";
}

int rudi_is_bass(int part) { return part >= NKIT && part < NKIT + NBASS; }

void rudi_pattern_defaults(pattern_t *p)
{
    int k;
    for (k = 0; k < NKIT; k++)
        p->rudi[RX_PRB0 + k] = 0xFF;                  /* both hands always (the kit's rudiment: dpart_t rsv[0], pattern_init) */
    for (k = 0; k < NBASS; k++) {
        uint8_t *x = &p->rudi[RX_BASS + 3 * k];
        x[0] = RUDI_DEF_RUD;
        x[1] = (uint8_t)(RUDI_DEF_INT << 4);          /* a fifth; not LIVE, accents on, 1X */
        x[2] = 0xFF;
    }
    for (k = 0; k < RUDI_BRK; k++)
        p->rudi[RX_RATE + k] = RUDI_RATE_1X + 1;
    p->rsv[2] = 0;                                    /* no pack on */
    rudi_brk_defaults(p);
}

/* the break's RUDI (build 9): Single Paradiddle over slices 1 and 2, 1X, both hands always, not LIVE */
void rudi_brk_defaults(pattern_t *p)
{
    p->brk.rsv[0] = RUDI_DEF_RUD;
    p->brk.rsv[1] = 0;
    p->rudi[RX_BRK] = (RUDI_RATE_1X + 1) << 4;
    p->rudi[RX_BRK_PRB] = 0xFF;
    p->rudi[RX_NOFIT] = p->rudi[RX_NOFIT + 1] = 0;    /* every part FIT on (build 11), 15 spare */
}

void rudi_pattern_widen(pattern_t *p, uint32_t old)
{
    if (old + RX_N <= sizeof(pattern_t))              /* no rudi[] at all (stock X0X, builds 1-2): all the defaults */
        rudi_pattern_defaults(p);
    else                                              /* builds 3-8: the break's RUDI bytes (build 9) take their */
        rudi_brk_defaults(p);                         /* defaults; a build-3 stream's rate bytes stay 0 = by the 2X flag */
}

/* the rate byte (RATE + 1; 0: a build-3 pattern, 1X or 2X by its flag) */
static int rate_of(unsigned b, int flag2x)
{
    if (b)
        return (int)((b - 1u) % RUDI_NRATES);
    return flag2x ? RUDI_RATE_2X : RUDI_RATE_1X;
}

void rudi_cfg_get(const pattern_t *p, int part, rudi_cfg_t *c)
{
    unsigned k = (unsigned)part % RUDI_NPARTS, prb;
    c->r_trk = c->l_trk = c->add = c->start = c->interval = 0;
    c->pack = (p->rsv[2] >> k) & 1u;
    c->fit = ((p->rudi[RX_NOFIT] >> k) & 1u) == 0;    /* build 11: stored off, so every older pattern fits */
    if (k < NKIT) {
        const dpart_t *d = &p->drum[k];
        unsigned t = d->rsv[1], f = p->rsv[k];
        c->rud = (uint8_t)(d->rsv[0] % RUDI_NUM);
        if (t) {                                       /* R + 1 in the high nibble, L + 1 in the low: 0 = the defaults */
            c->r_trk = (uint8_t)(((t >> 4) - 1u) % NDRUM);
            c->l_trk = (uint8_t)(((t & 15u) - 1u) % NDRUM);
        } else {
            c->r_trk = RUDI_DEF_R;
            c->l_trk = RUDI_DEF_L;
        }
        c->rate = rate_of(p->rudi[RX_RATE + k], (f & RUDI_F_2X) != 0);
        c->accent = (f & RUDI_F_NOACC) == 0;
        c->add = (f & RUDI_F_ADD) != 0;
        c->live = (f & RUDI_F_LIVE) != 0;
        c->start = (uint8_t)(f >> 4);                  /* the high nibble: 0 .. 15 */
        prb = p->rudi[RX_PRB0 + k];
    } else if (k == RUDI_BRK) {                        /* the break: brkpart_t rsv[2] and RX_BRK (build 9) */
        unsigned t = p->brk.rsv[1], f = p->rudi[RX_BRK];
        c->rud = (uint8_t)(p->brk.rsv[0] % RUDI_NUM);
        if (t) {                                       /* R + 1 in the high nibble, L + 1 in the low: 0 = the defaults */
            c->r_trk = (uint8_t)(((t >> 4) - 1u) & 7u);
            c->l_trk = (uint8_t)(((t & 15u) - 1u) & 7u);
        } else {
            c->r_trk = RUDI_DEF_BR;
            c->l_trk = RUDI_DEF_BL;
        }
        c->live = (f & RUDI_BF_LIVE) != 0;
        c->accent = 0;                                 /* the break has no accent */
        c->rate = rate_of(f >> 4, 0);
        prb = p->rudi[RX_BRK_PRB];
    } else {
        const uint8_t *x = &p->rudi[RX_BASS + 3 * (k - NKIT)];
        c->rud = (uint8_t)(x[0] % RUDI_NUM);
        c->live = (x[1] & RUDI_BF_LIVE) != 0;
        c->accent = (x[1] & RUDI_BF_NOACC) == 0;
        c->rate = rate_of(p->rudi[RX_RATE + k], (x[1] & RUDI_BF_2X) != 0);
        c->interval = (uint8_t)(x[1] >> 4);
        prb = x[2];
    }
    c->prb_r = (uint8_t)(prb >> 4);
    c->prb_l = (uint8_t)(prb & 15u);
}

void rudi_cfg_set(pattern_t *p, int part, const rudi_cfg_t *c)
{
    unsigned k = (unsigned)part % RUDI_NPARTS;
    uint8_t prb = (uint8_t)((c->prb_r & 15u) << 4 | (c->prb_l & 15u));
    p->rsv[2] = (uint8_t)((p->rsv[2] & ~(1u << k)) | ((c->pack ? 1u : 0u) << k));
    p->rudi[RX_NOFIT] = (uint8_t)((p->rudi[RX_NOFIT] & ~(1u << k)) | ((c->fit ? 0u : 1u) << k));
    if (k == RUDI_BRK) {                               /* the break (build 9) */
        p->brk.rsv[0] = (uint8_t)(c->rud % RUDI_NUM);
        p->brk.rsv[1] = (uint8_t)(((c->r_trk & 7u) + 1u) << 4 | ((c->l_trk & 7u) + 1u));
        p->rudi[RX_BRK] = (uint8_t)((c->live ? RUDI_BF_LIVE : 0u) | (c->rate % RUDI_NRATES + 1u) << 4);
        p->rudi[RX_BRK_PRB] = prb;
        return;
    }
    p->rudi[RX_RATE + k] = (uint8_t)(c->rate % RUDI_NRATES + 1u);
    if (k < NKIT) {
        dpart_t *d = &p->drum[k];
        unsigned f = 0;
        d->rsv[0] = (uint8_t)(c->rud % RUDI_NUM);
        d->rsv[1] = (uint8_t)(((c->r_trk % NDRUM) + 1u) << 4 | ((c->l_trk % NDRUM) + 1u));
        if (c->rate == RUDI_RATE_2X)
            f |= RUDI_F_2X;
        if (!c->accent)
            f |= RUDI_F_NOACC;
        if (c->add)
            f |= RUDI_F_ADD;
        if (c->live)
            f |= RUDI_F_LIVE;
        f |= (unsigned)(c->start & 15u) << 4;
        p->rsv[k] = (uint8_t)f;
        p->rudi[RX_PRB0 + k] = prb;
    } else {
        uint8_t *x = &p->rudi[RX_BASS + 3 * (k - NKIT)];
        unsigned f = (unsigned)(c->interval % RUDI_NINT) << 4;
        x[0] = (uint8_t)(c->rud % RUDI_NUM);
        if (c->live)
            f |= RUDI_BF_LIVE;
        if (!c->accent)
            f |= RUDI_BF_NOACC;
        if (c->rate == RUDI_RATE_2X)
            f |= RUDI_BF_2X;
        x[1] = (uint8_t)f;
        x[2] = prb;
    }
}

/* ---- the pack ------------------------------------------------------------------------------- */

void rudi_pack_defaults(rudi_pack_t *k)
{
    static const uint8_t D[8] = {15, 16, 21, 30, 18, 167, 4, 26};   /* paradiddles, flam tap, drag, ..., pataflafla */
    int i;
    for (i = 0; i < RUDI_PACK; i++)
        k->slot[i] = i < 8 ? D[i] : RUDI_DEF_RUD;
    k->order = RUDI_ORD_CHAIN;
    k->reps = 1;
    k->len = 8;
    k->rsv = 0;
}

int rudi_pack_len(const rudi_pack_t *k) { return k->len < 1 ? 1 : k->len > RUDI_PACK ? RUDI_PACK : k->len; }
int rudi_pack_reps(const rudi_pack_t *k) { return k->reps < 1 ? 1 : k->reps > 8 ? 8 : k->reps; }

int rudi_pack_slot(const rudi_pack_t *k, uint32_t laps)
{
    uint32_t n = (uint32_t)rudi_pack_len(k), j = laps / (uint32_t)rudi_pack_reps(k), pos = j % n;
    uint8_t order[RUDI_PACK];
    uint32_t i, r;
    if (k->order != RUDI_ORD_SHUFFLE || n < 2)
        return (int)pos;
    r = (j / n + 1u) * 2654435761u ^ 0x5bd1e995u;     /* this lap's order: Fisher-Yates from the lap's own seed */
    for (i = 0; i < n; i++)
        order[i] = (uint8_t)i;
    for (i = n - 1; i > 0; i--) {
        uint32_t x = (rudi_rand(&r) >> 8) % (i + 1u);
        uint8_t v = order[i];
        order[i] = order[x];
        order[x] = v;
    }
    return order[pos];
}

void rudi_pack_deal(rudi_pack_t *k, uint32_t entropy)
{
    int i, n = rudi_pack_len(k);
    for (i = 0; i < n; i++)
        k->slot[i] = (uint8_t)rudi_deal(entropy + (uint32_t)i * 7919u);
}

int rudi_now(const pattern_t *p, int part, uint32_t laps, const rudi_pack_t *packs, int *slot)
{
    rudi_cfg_t c;
    rudi_cfg_get(p, part, &c);
    *slot = -1;
    if (c.pack && packs) {
        const rudi_pack_t *k = &packs[(unsigned)part % RUDI_NPARTS];
        *slot = rudi_pack_slot(k, laps);
        return k->slot[*slot] % RUDI_NUM;
    }
    return c.rud;
}

/* ---- PRINT ---------------------------------------------------------------------------------- */

static void row_clear(uint32_t *m)
{
    int k;
    for (k = 0; k < NSW; k++)
        m[k] = 0;
}

static int bass_root(const bpart_t *bp)
{
    int n = 12 * ((int)bp->gen.base_oct + 1) + (int)bp->gen.root;
    return n < 0 ? 0 : n > 127 ? 127 : n;
}

static int bass_note(const bpart_t *bp, const rudi_cfg_t *c, int hand)
{
    int n = bass_root(bp) + (hand ? RUDI_INT[c->interval % RUDI_NINT] : 0);
    return n < 0 ? 0 : n > 127 ? 127 : n;
}

static int print_kit(pattern_t *p, int kit, const rudi_cfg_t *c, uint32_t *rng)
{
    dpart_t *d = &p->drum[kit];
    const rudiment_t *rd = &RUDIMENTS[c->rud];
    int len = d->len, s, i, n = 0;
    if (len < 1 || len > NSTEPS || rd->nHits < 1)
        return 0;
    if (c->fit)                                        /* build 10: the part as long as the sticking needs (build 11: FIT) */
        d->len = (uint8_t)(len = rudi_fit_len(rd->nHits, c->rate, len));
    if (!c->add) {
        row_clear(d->hit[c->r_trk]);
        if (c->l_trk != c->r_trk)
            row_clear(d->hit[c->l_trk]);
    }
    for (i = 0; (s = c->start + rudi_rate_pos(c->rate, i)) < len; i++) {   /* the sticking from START, looped to the part's length */
        const rudi_hit_t *h = &rd->hits[i % rd->nHits];
        if (h->hand < 0)
            continue;                                      /* a rest */
        if (!rudi_roll(h->hand ? c->prb_l : c->prb_r, rng))
            continue;                                      /* the dice said no */
        sm_set(d->hit[h->hand ? c->l_trk : c->r_trk], s);
        if (c->accent && h->accent)
            sm_set(d->accent, s);
        n++;
    }
    return n;
}

static int print_bass(pattern_t *p, int b, const rudi_cfg_t *c, uint32_t *rng)
{
    bpart_t *bp = &p->bass[b];
    const rudiment_t *rd = &RUDIMENTS[c->rud];
    int len = bp->len, s, t, i, n = 0;
    if (len < 1 || len > NSTEPS || rd->nHits < 1)
        return 0;
    if (c->fit)                                        /* build 10: the part as long as the sticking needs (build 11: FIT) */
        bp->len = (uint8_t)(len = rudi_fit_len(rd->nHits, c->rate, len));
    for (s = 0; s < len; s++)                              /* the line replaced: rests (the notes stay for the editor) */
        bp->step[s].flags = G_REST;
    for (i = 0; (s = rudi_rate_pos(c->rate, i)) < len; i++) {
        const rudi_hit_t *h = &rd->hits[i % rd->nHits];
        if (h->hand < 0 || !rudi_roll(h->hand ? c->prb_l : c->prb_r, rng))
            continue;
        bp->step[s].note = (uint8_t)bass_note(bp, c, h->hand);
        bp->step[s].flags = (uint8_t)(G_NOTE | (c->accent && h->accent ? BS_ACCENT : 0) | (h->grace ? BS_SLIDE : 0));
        for (t = s + 1; t < len && t < rudi_rate_pos(c->rate, i + 1); t++)
            bp->step[t].flags = G_TIE;                     /* above 1X: the note holds to the next hit's step */
        n++;
    }
    return n;
}

/* the break (build 9): the sticking over the bar's 16 steps from step 1: a hit turns its 16th on and pins the hand's
 * slice there; the rest of the bar is off (the gate shuts between hits: the chop). Replaces what was there */
static int print_brk(pattern_t *p, const rudi_cfg_t *c, uint32_t *rng)
{
    brkpart_t *b = &p->brk;
    const rudiment_t *rd = &RUDIMENTS[c->rud];
    int s, i, n = 0;
    if (rd->nHits < 1)
        return 0;
    b->steps = 0;
    for (s = 0; s < 16; s++)
        b->slice[s] = 0;
    for (i = 0; (s = rudi_rate_pos(c->rate, i)) < 16; i++) {
        const rudi_hit_t *h = &rd->hits[i % rd->nHits];
        if (h->hand < 0)
            continue;                                      /* a rest */
        if (!rudi_roll(h->hand ? c->prb_l : c->prb_r, rng))
            continue;                                      /* the dice said no */
        b->steps |= 1u << s;
        b->slice[s] = (uint8_t)((h->hand ? c->l_trk : c->r_trk) % 8u + 1u);
        n++;
    }
    return n;
}

int rudi_print(pattern_t *p, int part, uint32_t entropy)
{
    rudi_cfg_t c;
    uint32_t rng = entropy * 2654435761u + 0x9e3779b9u;
    unsigned k = (unsigned)part % RUDI_NPARTS;
    rudi_cfg_get(p, (int)k, &c);
    return k < NKIT ? print_kit(p, (int)k, &c, &rng)
         : k == RUDI_BRK ? print_brk(p, &c, &rng) : print_bass(p, (int)(k - NKIT), &c, &rng);
}

/* ---- LIVE ----------------------------------------------------------------------------------- */

/* the hit of a sticking on step s (from start, at the rate): 0 none (a rest, a step between hits, before START), else
 * 1 and *h; *held: the steps since the hit before (a step between hits at 1.5X and above), else 0 */
static int hit_at(const rudiment_t *rd, int s, unsigned start, int rate, uint32_t carry, const rudi_hit_t **h, int *held)
{
    int i;
    *held = 0;
    if (s < 0 || (unsigned)s < start || rd->nHits < 1)
        return 0;
    *held = rudi_rate_at(rate, s - (int)start, &i);
    if (*held)
        return 0;
    *h = &rd->hits[(carry + (uint32_t)i) % (uint32_t)rd->nHits];   /* carry: the hits the bars before took (build 10) */
    return (*h)->hand >= 0;
}

/* build 10: LIVE carries the sticking on across the bars when no pack is on: the hits the laps before took, so a
 * rudiment that does not divide the part goes on where it was instead of starting over at step 1 (build 11: only
 * with FIT on; FIT off restarts the sticking every bar, the one-bar feel of builds 3-9) */
static uint32_t live_carry(const rudi_cfg_t *c, int slot, uint32_t laps, int len)
{
    return slot >= 0 || !c->fit ? 0u : laps * (uint32_t)rudi_hits_in(c->rate, len - (int)c->start);
}

int rudi_fit_len(int hits, int rate, int len)
{
    int n = RUDI_RATE_N6[rate % RUDI_NRATES], m, cyc, fit;
    if (hits < 1 || len < 1)
        return len;
    for (m = 1; (hits * m * n) % 6; m++)                /* whole stickings until the hits land on whole steps */
        ;
    cyc = hits * m * n / 6;
    if (cyc > NSTEPS || len % cyc == 0)
        return len;
    fit = (len + cyc - 1) / cyc * cyc;
    return fit <= NSTEPS ? fit : NSTEPS / cyc * cyc;
}

int rudi_live(const pattern_t *p, int kit, int s, uint32_t laps, const rudi_pack_t *packs, rudi_step_t *o)
{
    rudi_cfg_t c;
    const rudiment_t *rd;
    const rudi_hit_t *h;
    int slot, held;
    o->mask = o->hits = 0;
    o->accent = o->grace = o->hand = 0;
    o->prob = RUDI_PRB_MAX;
    rudi_cfg_get(p, kit, &c);
    if (!c.live)
        return 0;
    o->mask = 1u << c.r_trk | 1u << c.l_trk;
    rd = &RUDIMENTS[rudi_now(p, kit, laps, packs, &slot)];
    if (!hit_at(rd, s, c.start, c.rate, live_carry(&c, slot, laps, p->drum[kit % NKIT].len), &h, &held))
        return 1;
    o->hits = 1u << (h->hand ? c.l_trk : c.r_trk);
    o->accent = c.accent && h->accent;
    o->grace = h->grace != 0;
    o->hand = (uint8_t)h->hand;
    o->prob = h->hand ? c.prb_l : c.prb_r;
    return 1;
}

int rudi_live_brk(const pattern_t *p, int s, uint32_t laps, const rudi_pack_t *packs, int *slice, uint8_t *prob)
{
    rudi_cfg_t c;
    const rudi_hit_t *h;
    int slot, held;
    *slice = -1;
    *prob = RUDI_PRB_MAX;
    rudi_cfg_get(p, RUDI_BRK, &c);
    if (!c.live)
        return 0;
    if (!hit_at(&RUDIMENTS[rudi_now(p, RUDI_BRK, laps, packs, &slot)], s & 15, 0, c.rate, live_carry(&c, slot, laps, 16),
                &h, &held))
        return 1;
    *slice = (h->hand ? c.l_trk : c.r_trk) % 8;
    *prob = h->hand ? c.prb_l : c.prb_r;
    return 1;
}

int rudi_live_bass(const pattern_t *p, int b, int s, uint32_t laps, const rudi_pack_t *packs, bstep_t *st, uint8_t *prob)
{
    rudi_cfg_t c;
    const rudiment_t *rd;
    const rudi_hit_t *h, *g;
    const bpart_t *bp = &p->bass[b & 1];
    int slot, held, x;
    uint32_t carry;
    *prob = RUDI_PRB_MAX;
    st->note = (uint8_t)bass_root(bp);
    st->flags = G_REST;
    rudi_cfg_get(p, NKIT + (b & 1), &c);
    if (!c.live)
        return 0;
    rd = &RUDIMENTS[rudi_now(p, NKIT + (b & 1), laps, packs, &slot)];
    carry = live_carry(&c, slot, laps, bp->len);
    if (!hit_at(rd, s, 0, c.rate, carry, &h, &held)) {
        if (held && hit_at(rd, s - held, 0, c.rate, carry, &g, &x))
            st->flags = G_TIE;                             /* above 1X: the hit before holds through this step */
        return 1;
    }
    st->note = (uint8_t)bass_note(bp, &c, h->hand);
    st->flags = (uint8_t)(G_NOTE | (c.accent && h->accent ? BS_ACCENT : 0) | (h->grace ? BS_SLIDE : 0));
    *prob = h->hand ? c.prb_l : c.prb_r;
    return 1;
}

int rudi_deal(uint32_t entropy)
{
    uint32_t x = entropy * 2654435761u + 0x9e3779b9u;    /* a hash of the moment: xorshift once more */
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return (int)((x >> 8) % RUDI_NUM);
}
