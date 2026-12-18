/* SPDX-License-Identifier: GPL-3.0-only */
/* RUDI (seq/rudi.c): the table is sound, the settings round-trip through the pattern's spare bytes, and PRINT writes
 * the sticking as promised: the hands' rows, the accents, 2X, START, REPLACE / ADD, the loop to the part's length. */
#include <stdio.h>
#include <string.h>
#include "seq/rudi.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

/* rudi_live before build 3's PACK and dice: pass 0, no packs */
static int live(const pattern_t *p, int kit, int s, uint32_t *mask, uint32_t *hits, int *acc)
{
    rudi_step_t o;
    int r = rudi_live(p, kit, s, 0, 0, &o);
    *mask = o.mask;
    *hits = o.hits;
    *acc = o.accent;
    return r;
}

static int row_count(const uint32_t *m, int len)
{
    int s, n = 0;
    for (s = 0; s < len; s++)
        n += sm_get(m, s);
    return n;
}

int main(void)
{
    pattern_t p;
    rudi_cfg_t c, d;
    int i, s, n;
    /* the table */
    for (i = 0; i < RUDI_NUM; i++) {
        const rudiment_t *r = rudi_get(i);
        int h, rests = 0;
        CHECK(r->nHits >= 1 && r->nHits <= 64);
        CHECK(r->name && r->name[0]);
        CHECK(r->sname && strlen(r->sname) <= 9);
        CHECK(r->triplet <= 1);
        CHECK(rudi_cat_name(i)[0]);
        for (h = 0; h < r->nHits; h++) {
            CHECK(r->hits[h].hand >= -1 && r->hits[h].hand <= 1);
            rests += r->hits[h].hand < 0;
        }
        CHECK(rests < r->nHits);                          /* every rudiment has a hit */
    }
    CHECK(rudi_get(RUDI_NUM) == rudi_get(0));             /* modulo */
    CHECK(!strcmp(rudi_get(RUDI_DEF_RUD)->name, "Single Paradiddle"));
    printf("  ok   %d rudiments, %d banks\n", RUDI_NUM, RUDI_NBANKS);

    /* the settings: a fresh pattern's defaults, then a round trip of every field at its edges */
    pattern_init(&p, 1, 2);
    rudi_cfg_get(&p, 0, &c);
    CHECK(c.rud == RUDI_DEF_RUD && c.r_trk == RUDI_DEF_R && c.l_trk == RUDI_DEF_L);
    CHECK(c.rate == RUDI_RATE_1X && c.accent && !c.add && !c.start);
    memset(&p.drum[1].rsv, 0, 2);                         /* a project saved before RUDI: zeros */
    p.rsv[1] = 0;
    rudi_cfg_get(&p, 1, &c);
    CHECK(c.rud == 0 && c.r_trk == RUDI_DEF_R && c.l_trk == RUDI_DEF_L && c.accent);
    c.rud = RUDI_NUM - 1; c.r_trk = NDRUM - 1; c.l_trk = 0; c.rate = RUDI_RATE_2X; c.accent = 0; c.add = 1; c.start = 15;
    rudi_cfg_set(&p, 1, &c);
    rudi_cfg_get(&p, 1, &d);
    CHECK(!memcmp(&c, &d, sizeof c));
    rudi_cfg_get(&p, 0, &d);                              /* the other kit's untouched */
    CHECK(d.rud == RUDI_DEF_RUD && d.r_trk == RUDI_DEF_R);
    c.rud = 7; c.r_trk = 0; c.l_trk = NDRUM - 1; c.rate = RUDI_RATE_1X; c.accent = 1; c.add = 0; c.start = 0;
    rudi_cfg_set(&p, 1, &c);
    rudi_cfg_get(&p, 1, &d);
    CHECK(!memcmp(&c, &d, sizeof c));
    printf("  ok   settings round-trip\n");

    /* PRINT: Single Paradiddle (R L R R  L R L L, accents on hits 1 and 5) onto SD / RS, 16 steps */
    pattern_init(&p, 1, 2);
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 16);
    for (s = 0; s < 16; s++) {
        static const uint8_t R[16] = {1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0};
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], s) == R[s]);
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_L], s) == !R[s]);
        CHECK(sm_get(p.drum[0].accent, s) == (s % 4 == 0));
    }
    for (i = 0; i < NDRUM; i++)                           /* nothing else written; the 808 untouched */
        if (i != RUDI_DEF_R && i != RUDI_DEF_L)
            CHECK(!sm_any(p.drum[0].hit[i]));
    for (i = 0; i < NDRUM; i++)
        CHECK(!sm_any(p.drum[1].hit[i]));
    printf("  ok   print: the sticking, the accents\n");

    /* REPLACE clears the hands' rows (not the others); ADD keeps what was there */
    sm_set(p.drum[0].hit[0], 3);                           /* a BD hit stays */
    rudi_cfg_get(&p, 0, &c);
    c.rud = 0;                                            /* Single Stroke Roll: R L R L ... */
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 16);
    for (s = 0; s < 16; s++) {
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], s) == (s % 2 == 0));
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_L], s) == (s % 2 == 1));
    }
    CHECK(sm_get(p.drum[0].hit[0], 3));
    CHECK(sm_get(p.drum[0].accent, 0));                   /* accents are never cleared by a print */
    c.add = 1; c.rud = RUDI_DEF_RUD;
    rudi_cfg_set(&p, 0, &c);
    rudi_print(&p, 0, 1u);
    CHECK(row_count(p.drum[0].hit[RUDI_DEF_R], 16) == 8 + 4);   /* the roll's 8 and the paradiddle's new 4 (L steps 1, 5, 9, 13 stay) */
    CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], 3));
    printf("  ok   replace / add\n");

    /* 2X: a hit every second step; START: from that step; 64 steps: the loop fills them */
    pattern_init(&p, 1, 2);
    rudi_cfg_get(&p, 0, &c);
    c.rate = RUDI_RATE_2X;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 8);
    CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], 0) && !sm_get(p.drum[0].hit[RUDI_DEF_R], 1) && sm_get(p.drum[0].hit[RUDI_DEF_L], 2));
    c.rate = RUDI_RATE_1X; c.start = 4;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 12);
    CHECK(!sm_get(p.drum[0].hit[RUDI_DEF_R], 0) && !sm_get(p.drum[0].hit[RUDI_DEF_L], 3) && sm_get(p.drum[0].hit[RUDI_DEF_R], 4));
    c.start = 0;
    rudi_cfg_set(&p, 0, &c);
    p.drum[0].len = 64;
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 64);
    CHECK(sm_get(p.drum[0].hit[RUDI_DEF_L], 63) && sm_get(p.drum[0].hit[RUDI_DEF_R], 61));
    p.drum[0].len = 3;                                    /* a short part grows to the sticking (build 10): 8 steps, 8 hits */
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 8 && p.drum[0].len == 8);
    printf("  ok   2X, start, lengths\n");

    /* the same track for both hands: one row, every hit */
    pattern_init(&p, 1, 2);
    rudi_cfg_get(&p, 0, &c);
    c.l_trk = c.r_trk;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0, 1u);
    CHECK(n == 16 && row_count(p.drum[0].hit[RUDI_DEF_R], 16) == 16);

    /* every rudiment prints without a fault, on both kits, every rate */
    for (i = 0; i < RUDI_NUM; i++) {
        pattern_init(&p, 1, 2);
        c.rud = (uint8_t)i; c.r_trk = 1; c.l_trk = 5; c.rate = (uint8_t)((i & 1) ? RUDI_RATE_2X : RUDI_RATE_1X); c.accent = 1; c.add = 0; c.start = (uint8_t)(i & 15);
        rudi_cfg_set(&p, i & 1, &c);
        n = rudi_print(&p, i & 1, 1u);
        CHECK(n >= 0 && n <= p.drum[i & 1].len && p.drum[i & 1].len <= NSTEPS && p.drum[i & 1].len % 1 == 0);
    }
    /* LIVE: off, the rows play; on, the hands' tracks come from the generator: the paradiddle step by step, its
     * accents, 2X's gaps, START's silence before, and nothing written */
    {
        uint32_t mask, hits;
        int acc;
        pattern_init(&p, 1, 2);
        CHECK(!live(&p, 0, 0, &mask, &hits, &acc) && !mask && !hits);
        rudi_cfg_get(&p, 0, &c);
        c.live = 1;
        rudi_cfg_set(&p, 0, &c);
        rudi_cfg_get(&p, 0, &d);
        CHECK(d.live == 1 && d.rud == RUDI_DEF_RUD);
        CHECK(!live(&p, 1, 0, &mask, &hits, &acc));         /* the other kit: off */
        for (s = 0; s < 64; s++) {
            static const uint8_t R[8] = {1, 0, 1, 1, 0, 1, 0, 0};
            CHECK(live(&p, 0, s, &mask, &hits, &acc) == 1);
            CHECK(mask == (1u << RUDI_DEF_R | 1u << RUDI_DEF_L));
            CHECK(hits == (R[s % 8] ? 1u << RUDI_DEF_R : 1u << RUDI_DEF_L));
            CHECK(acc == (s % 4 == 0));
        }
        for (i = 0; i < NDRUM; i++)
            CHECK(!sm_any(p.drum[0].hit[i]));                     /* nothing written */
        c.rate = RUDI_RATE_2X;
        rudi_cfg_set(&p, 0, &c);
        CHECK(live(&p, 0, 0, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_R);
        CHECK(live(&p, 0, 1, &mask, &hits, &acc) && !hits);
        CHECK(live(&p, 0, 2, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_L);
        c.rate = RUDI_RATE_1X; c.start = 4; c.accent = 0;
        rudi_cfg_set(&p, 0, &c);
        CHECK(live(&p, 0, 3, &mask, &hits, &acc) && !hits && mask);
        CHECK(live(&p, 0, 4, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_R && !acc);
        c.start = 0; c.rud = 3;                                   /* Multiple Bounce Roll: 2 hits, both hands */
        c.r_trk = c.l_trk = 0;
        rudi_cfg_set(&p, 0, &c);
        CHECK(live(&p, 0, 0, &mask, &hits, &acc) && mask == 1u && hits == 1u);
        CHECK(live(&p, 0, 1, &mask, &hits, &acc) && hits == 1u);
        printf("  ok   live\n");
    }


    /* build 3: the hands' dice and PACK in the settings, every part; the 303s' interval */
    {
        int part;
        pattern_init(&p, 1, 2);
        for (part = 0; part < RUDI_NPARTS; part++) {
            rudi_cfg_get(&p, part, &c);
            CHECK(c.prb_r == RUDI_PRB_MAX && c.prb_l == RUDI_PRB_MAX && !c.pack && !c.live && c.rate == RUDI_RATE_1X);
            CHECK(c.accent == (part != RUDI_BRK));          /* the break has no accent */
            CHECK(c.rud == RUDI_DEF_RUD);
            CHECK(rudi_is_bass(part) == (part >= NKIT && part < NKIT + NBASS));
            if (rudi_is_bass(part))
                CHECK(c.interval == RUDI_DEF_INT);
            c.prb_r = 3; c.prb_l = 0; c.pack = 1; c.live = 1; c.accent = 0; c.rate = RUDI_RATE_4X; c.rud = 100; c.interval = 15;
            rudi_cfg_set(&p, part, &c);
            rudi_cfg_get(&p, part, &d);
            CHECK(d.prb_r == 3 && d.prb_l == 0 && d.pack && d.live && !d.accent && d.rate == RUDI_RATE_4X && d.rud == 100);
            CHECK(!rudi_is_bass(part) || d.interval == 15);
            CHECK((p.rsv[2] >> part) & 1u);
        }
        for (part = 0; part < RUDI_NPARTS; part++) {    /* each part's own bytes: setting one left the others as set */
            rudi_cfg_get(&p, part, &d);
            CHECK(d.prb_r == 3 && d.pack && d.rud == 100);
        }
        rudi_cfg_get(&p, 0, &c);
        c.pack = 0;
        rudi_cfg_set(&p, 0, &c);
        CHECK(p.rsv[2] == 0x1E);
        printf("  ok   build 3 settings, %d parts\n", RUDI_NPARTS);
    }

    /* the dice: always, never, about the asked share */
    {
        uint32_t r = 77;
        int k, hits = 0;
        for (k = 0; k < 1000; k++) {
            CHECK(rudi_roll(RUDI_PRB_MAX, &r));
            CHECK(!rudi_roll(0, &r));
            hits += rudi_roll(5, &r);                     /* a third */
        }
        CHECK(hits > 250 && hits < 420);
        printf("  ok   dice: 5/15 -> %d of 1000\n", hits);
    }

    /* PRINT rolls the dice: the L hand at 0 writes nothing, the R hand everything */
    pattern_init(&p, 1, 2);
    rudi_cfg_get(&p, 0, &c);
    c.prb_l = 0;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0, 5u);
    CHECK(n == 8);
    CHECK(row_count(p.drum[0].hit[RUDI_DEF_R], 16) == 8 && row_count(p.drum[0].hit[RUDI_DEF_L], 16) == 0);
    c.prb_l = RUDI_PRB_MAX; c.prb_r = 7;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0, 9u);
    CHECK(row_count(p.drum[0].hit[RUDI_DEF_L], 16) == 8 && row_count(p.drum[0].hit[RUDI_DEF_R], 16) < 8);
    CHECK(rudi_print(&p, 0, 9u) == n);                    /* the same entropy: the same print */
    printf("  ok   print with the dice\n");

    /* the pack: the slot a pass plays; CHAIN in order, REPS passes each, SHUFFLE every slot once a lap, a new order */
    {
        rudi_pack_t pk;
        uint32_t lap, j;
        int seen[RUDI_PACK], same = 1, first[RUDI_PACK];
        rudi_pack_defaults(&pk);
        CHECK(rudi_pack_len(&pk) == 8 && rudi_pack_reps(&pk) == 1 && pk.order == RUDI_ORD_CHAIN);
        CHECK(pk.slot[0] == RUDI_DEF_RUD);
        for (j = 0; j < 20; j++)
            CHECK(rudi_pack_slot(&pk, j) == (int)(j % 8));
        pk.reps = 3;
        for (j = 0; j < 48; j++)
            CHECK(rudi_pack_slot(&pk, j) == (int)(j / 3 % 8));
        pk.reps = 0;                                      /* reads as 1 */
        pk.len = 0;                                       /* reads as 1 */
        CHECK(rudi_pack_slot(&pk, 5) == 0);
        pk.len = 16;
        pk.order = RUDI_ORD_SHUFFLE;
        for (lap = 0; lap < 6; lap++) {
            for (j = 0; j < RUDI_PACK; j++)
                seen[j] = 0;
            for (j = 0; j < RUDI_PACK; j++) {
                int sl = rudi_pack_slot(&pk, lap * RUDI_PACK + j);
                CHECK(sl >= 0 && sl < RUDI_PACK);
                seen[sl]++;
                if (lap == 0)
                    first[j] = sl;
                else if (first[j] != sl)
                    same = 0;
                CHECK(rudi_pack_slot(&pk, lap * RUDI_PACK + j) == sl);   /* a pure function */
            }
            for (j = 0; j < RUDI_PACK; j++)
                CHECK(seen[j] == 1);                      /* every slot once a lap */
        }
        CHECK(!same);                                     /* the laps differ */
        pk.len = 1;
        CHECK(rudi_pack_slot(&pk, 3) == 0);
        rudi_pack_defaults(&pk);
        rudi_pack_deal(&pk, 123u);
        for (j = 0; j < 8; j++)
            CHECK(pk.slot[j] < RUDI_NUM);
        CHECK(pk.slot[8] == RUDI_DEF_RUD);                /* past LEN: untouched */
        /* rudi_now: the pack's slot when PACK is on, RUDMT when off */
        {
            rudi_pack_t packs[RUDI_NPARTS];
            int slot;
            for (j = 0; j < RUDI_NPARTS; j++)
                rudi_pack_defaults(&packs[j]);
            pattern_init(&p, 1, 2);
            CHECK(rudi_now(&p, 1, 7, packs, &slot) == RUDI_DEF_RUD && slot == -1);
            rudi_cfg_get(&p, 1, &c);
            c.pack = 1;
            rudi_cfg_set(&p, 1, &c);
            CHECK(rudi_now(&p, 1, 0, packs, &slot) == 15 && slot == 0);
            CHECK(rudi_now(&p, 1, 1, packs, &slot) == 16 && slot == 1);
            CHECK(rudi_now(&p, 1, 9, packs, &slot) == 16 && slot == 1);
            CHECK(rudi_now(&p, 1, 9, 0, &slot) == RUDI_DEF_RUD && slot == -1);   /* no packs given */
            {
                rudi_step_t o;
                rudi_live(&p, 1, 0, 1, packs, &o);         /* off: LIVE is off */
                CHECK(!o.mask);
                c.live = 1;
                rudi_cfg_set(&p, 1, &c);
                CHECK(rudi_live(&p, 1, 0, 1, packs, &o) && o.hits == 1u << RUDI_DEF_R);   /* Double Paradiddle: R first */
                CHECK(rudi_live(&p, 1, 1, 1, packs, &o) && o.hits == 1u << RUDI_DEF_L && o.hand == 1);
                CHECK(rudi_live(&p, 1, 2, 1, packs, &o) && o.hits == 1u << RUDI_DEF_R);
                CHECK(rudi_live(&p, 1, 3, 1, packs, &o) && o.hits == 1u << RUDI_DEF_L);
                CHECK(rudi_live(&p, 1, 4, 1, packs, &o) && o.hits == 1u << RUDI_DEF_R);
                CHECK(rudi_live(&p, 1, 5, 1, packs, &o) && o.hits == 1u << RUDI_DEF_R);   /* R L R L R R */
                CHECK(o.prob == RUDI_PRB_MAX);
                c.prb_r = 4;
                rudi_cfg_set(&p, 1, &c);
                CHECK(rudi_live(&p, 1, 0, 1, packs, &o) && o.prob == 4);
                CHECK(rudi_live(&p, 1, 1, 1, packs, &o) && o.prob == RUDI_PRB_MAX);
            }
        }
        printf("  ok   pack\n");
    }

    /* the 303: LIVE's steps (root, the L hand's interval, accents, a grace note a slide, 2X a tie), and PRINT */
    {
        bstep_t st;
        uint8_t prob;
        int root;
        pattern_init(&p, 1, 2);
        root = 12 * (p.bass[0].gen.base_oct + 1) + p.bass[0].gen.root;
        CHECK(!rudi_live_bass(&p, 0, 0, 0, 0, &st, &prob) && bstep_gate(&st) == G_REST);
        rudi_cfg_get(&p, NKIT, &c);
        c.live = 1;
        rudi_cfg_set(&p, NKIT, &c);
        CHECK(rudi_live_bass(&p, 0, 0, 0, 0, &st, &prob) && bstep_gate(&st) == G_NOTE && st.note == root &&
              (st.flags & BS_ACCENT) && prob == RUDI_PRB_MAX);
        CHECK(rudi_live_bass(&p, 0, 1, 0, 0, &st, &prob) && bstep_gate(&st) == G_NOTE && st.note == root + 7 &&
              !(st.flags & BS_ACCENT));
        CHECK(!rudi_live_bass(&p, 1, 1, 0, 0, &st, &prob));             /* 303 B: off */
        c.interval = 0;                                                 /* an octave down */
        c.accent = 0;
        c.prb_l = 2;
        rudi_cfg_set(&p, NKIT, &c);
        CHECK(rudi_live_bass(&p, 0, 1, 0, 0, &st, &prob) && st.note == root - 12 && !(st.flags & BS_ACCENT) && prob == 2);
        c.rate = RUDI_RATE_2X;
        rudi_cfg_set(&p, NKIT, &c);
        CHECK(rudi_live_bass(&p, 0, 0, 0, 0, &st, &prob) && bstep_gate(&st) == G_NOTE);
        CHECK(rudi_live_bass(&p, 0, 1, 0, 0, &st, &prob) && bstep_gate(&st) == G_TIE && prob == RUDI_PRB_MAX);
        CHECK(rudi_live_bass(&p, 0, 2, 0, 0, &st, &prob) && bstep_gate(&st) == G_NOTE && st.note == root - 12);
        c.rate = RUDI_RATE_1X;
        c.rud = 19;                                                     /* Flam: grace notes */
        rudi_cfg_set(&p, NKIT, &c);
        {
            const rudiment_t *fl = rudi_get(19);
            int g = -1, h;
            for (h = 0; h < fl->nHits; h++)
                if (fl->hits[h].grace && fl->hits[h].hand >= 0)
                    g = h;
            CHECK(g >= 0);
            CHECK(rudi_live_bass(&p, 0, g, 0, 0, &st, &prob) && (st.flags & BS_SLIDE));
        }
        /* PRINT: the line replaced by the sticking, 2X ties */
        c.rud = RUDI_DEF_RUD; c.accent = 1; c.prb_l = RUDI_PRB_MAX; c.interval = RUDI_DEF_INT; c.live = 0;
        rudi_cfg_set(&p, NKIT, &c);
        p.bass[0].step[3].flags = G_NOTE;
        n = rudi_print(&p, NKIT, 1u);
        CHECK(n == 16);
        for (s = 0; s < 16; s++) {
            static const uint8_t R[16] = {1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0};
            CHECK(bstep_gate(&p.bass[0].step[s]) == G_NOTE);
            CHECK(p.bass[0].step[s].note == root + (R[s] ? 0 : 7));
            CHECK(((p.bass[0].step[s].flags & BS_ACCENT) != 0) == (s % 4 == 0));
        }
        CHECK(bstep_gate(&p.bass[0].step[16]) == G_REST);               /* past the part's length */
        c.rate = RUDI_RATE_2X;
        rudi_cfg_set(&p, NKIT, &c);
        n = rudi_print(&p, NKIT, 1u);
        CHECK(n == 8);
        CHECK(bstep_gate(&p.bass[0].step[0]) == G_NOTE && bstep_gate(&p.bass[0].step[1]) == G_TIE);
        CHECK(bstep_gate(&p.bass[0].step[14]) == G_NOTE && bstep_gate(&p.bass[0].step[15]) == G_TIE);
        CHECK(bstep_gate(&p.bass[1].step[0]) == G_REST);                /* 303 B untouched */
        printf("  ok   303\n");
    }

    /* build 4: RATE 1.5X, 3X, 4X: the hits' steps, prints (kit and 303 with ties to the next hit), LIVE's held steps,
     * the rate byte round trip, and a build-3 pattern (rate byte 0) read by its 2X flag */
    {
        pattern_t p;
        rudi_cfg_t c, d;
        bstep_t st;
        uint8_t prob;
        uint32_t mask, hits;
        int acc, s, n, i, hit;
        static const int P15[8] = {0, 1, 3, 4, 6, 7, 9, 10};
        static const int P133[7] = {0, 1, 2, 4, 5, 6, 8}, P167[7] = {0, 1, 3, 5, 6, 8, 10};
        static const int P25[7] = {0, 2, 5, 7, 10, 12, 15}, P35[5] = {0, 3, 7, 10, 14};
        for (i = 0; i < 8; i++)
            CHECK(rudi_rate_pos(RUDI_RATE_15X, i) == P15[i]);
        for (i = 0; i < 7; i++)                                           /* build 6: thirds and halves, one rule */
            CHECK(rudi_rate_pos(RUDI_RATE_133X, i) == P133[i] && rudi_rate_pos(RUDI_RATE_167X, i) == P167[i] &&
                  rudi_rate_pos(RUDI_RATE_25X, i) == P25[i]);
        for (i = 0; i < 5; i++)
            CHECK(rudi_rate_pos(RUDI_RATE_35X, i) == P35[i]);
        for (i = 0; i < 16; i++)                                          /* every rate: pos and at agree on every step */
            for (s = 0; s < 64; s++) {
                int r = i % RUDI_NRATES, held = rudi_rate_at(r, s, &hit), k;
                CHECK(hit >= 0 && held >= 0 && rudi_rate_pos(r, hit) + held == s && rudi_rate_pos(r, hit + 1) > s);
                for (k = 0; k < RUDI_NRATES; k++)
                    CHECK(rudi_rate_ui(rudi_rate_st(k)) == k && rudi_rate_st(rudi_rate_ui(k)) == k);
            }
        CHECK(rudi_rate_at(RUDI_RATE_35X, 6, &hit) == 3 && hit == 1);     /* 3.5X: hit 1 on 3, held 4 5 6 */
        CHECK(rudi_rate_at(RUDI_RATE_25X, 5, &hit) == 0 && hit == 2);
        CHECK(rudi_rate_ui(RUDI_RATE_3X) == 6 && rudi_rate_st(1) == RUDI_RATE_133X);   /* the knob: 1X .. 4X ascending */
        CHECK(rudi_rate_pos(RUDI_RATE_3X, 5) == 15 && rudi_rate_pos(RUDI_RATE_4X, 3) == 12 && rudi_rate_pos(RUDI_RATE_1X, 9) == 9);
        CHECK(rudi_rate_at(RUDI_RATE_15X, 0, &hit) == 0 && hit == 0);
        CHECK(rudi_rate_at(RUDI_RATE_15X, 1, &hit) == 0 && hit == 1);
        CHECK(rudi_rate_at(RUDI_RATE_15X, 2, &hit) == 1);                 /* held: one step after hit 1 */
        CHECK(rudi_rate_at(RUDI_RATE_15X, 3, &hit) == 0 && hit == 2);
        CHECK(rudi_rate_at(RUDI_RATE_3X, 7, &hit) == 1 && hit == 2);
        CHECK(rudi_rate_at(RUDI_RATE_4X, 11, &hit) == 3 && hit == 2);
        CHECK(rudi_rate_at(RUDI_RATE_4X, 12, &hit) == 0 && hit == 3);
        pattern_init(&p, 1, 2);
        rudi_cfg_get(&p, 0, &c);
        c.rate = RUDI_RATE_3X;                                            /* a paradiddle at 3X: R L R R L R .. on 0 3 6 9 12 15 */
        rudi_cfg_set(&p, 0, &c);
        rudi_cfg_get(&p, 0, &d);
        CHECK(d.rate == RUDI_RATE_3X && p.rudi[RX_RATE] == RUDI_RATE_3X + 1 && !(p.rsv[0] & RUDI_F_2X));
        n = rudi_print(&p, 0, 1u);                                        /* (build 10: the part grows to 24: 8 hits) */
        CHECK(n == 8 && p.drum[0].len == 24);
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], 0) && sm_get(p.drum[0].hit[RUDI_DEF_L], 3) && sm_get(p.drum[0].hit[RUDI_DEF_R], 6) &&
              sm_get(p.drum[0].hit[RUDI_DEF_R], 9) && sm_get(p.drum[0].hit[RUDI_DEF_L], 12) && sm_get(p.drum[0].hit[RUDI_DEF_R], 15));
        CHECK(!sm_get(p.drum[0].hit[RUDI_DEF_R], 1) && !sm_get(p.drum[0].hit[RUDI_DEF_L], 1) && !sm_get(p.drum[0].hit[RUDI_DEF_R], 2));
        c.rate = RUDI_RATE_15X;                                           /* 1.5X: 0 1 3 4 6 7 9 10 12 13 15 = 11 hits */
        c.live = 1;
        rudi_cfg_set(&p, 0, &c);
        n = rudi_print(&p, 0, 1u);                                        /* (build 10: 24 steps, 16 hits) */
        CHECK(n == 16 && p.drum[0].len == 24);
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], 0) && sm_get(p.drum[0].hit[RUDI_DEF_L], 1) && sm_get(p.drum[0].hit[RUDI_DEF_R], 3) &&
              sm_get(p.drum[0].hit[RUDI_DEF_R], 4) && !sm_get(p.drum[0].hit[RUDI_DEF_R], 2) && !sm_get(p.drum[0].hit[RUDI_DEF_L], 2));
        CHECK(live(&p, 0, 2, &mask, &hits, &acc) && !hits);              /* LIVE: nothing on a held step */
        CHECK(live(&p, 0, 3, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_R);
        c.rate = RUDI_RATE_4X; c.start = 2;
        rudi_cfg_set(&p, 0, &c);
        CHECK(live(&p, 0, 2, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_R);
        CHECK(live(&p, 0, 5, &mask, &hits, &acc) && !hits);
        CHECK(live(&p, 0, 6, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_L);
        /* the 303 at 4X: a note every fourth step, tied through the three after; LIVE the same; 1.5X's ties on the long gaps */
        rudi_cfg_get(&p, NKIT, &c);
        c.rate = RUDI_RATE_4X;
        rudi_cfg_set(&p, NKIT, &c);
        n = rudi_print(&p, NKIT, 1u);                                     /* (build 10: 32 steps, 8 hits) */
        CHECK(n == 8 && p.bass[0].len == 32);
        for (s = 0; s < 16; s++)
            CHECK(bstep_gate(&p.bass[0].step[s]) == (s % 4 == 0 ? G_NOTE : G_TIE));
        c.live = 1;
        rudi_cfg_set(&p, NKIT, &c);
        CHECK(rudi_live_bass(&p, 0, 4, 0, 0, &st, &prob) && bstep_gate(&st) == G_NOTE);
        CHECK(rudi_live_bass(&p, 0, 5, 0, 0, &st, &prob) && bstep_gate(&st) == G_TIE);
        CHECK(rudi_live_bass(&p, 0, 7, 0, 0, &st, &prob) && bstep_gate(&st) == G_TIE);
        c.rate = RUDI_RATE_15X; c.live = 0;
        rudi_cfg_set(&p, NKIT, &c);
        n = rudi_print(&p, NKIT, 1u);                                     /* (build 10: 32 -> 36 steps, 24 hits) */
        CHECK(n == 24 && p.bass[0].len == 36);
        CHECK(bstep_gate(&p.bass[0].step[0]) == G_NOTE && bstep_gate(&p.bass[0].step[1]) == G_NOTE &&
              bstep_gate(&p.bass[0].step[2]) == G_TIE && bstep_gate(&p.bass[0].step[3]) == G_NOTE);
        /* a build-3 pattern: its rate bytes 0, the 2X flags say the rate; the first set writes the byte */
        pattern_init(&p, 1, 2);
        memset(&p.rudi[RX_RATE], 0, 4);
        p.rsv[1] |= RUDI_F_2X;
        p.rudi[RX_BASS + 3 + 1] |= RUDI_BF_2X;
        rudi_cfg_get(&p, 0, &c);
        CHECK(c.rate == RUDI_RATE_1X);
        rudi_cfg_get(&p, 1, &c);
        CHECK(c.rate == RUDI_RATE_2X);
        rudi_cfg_get(&p, NKIT, &c);
        CHECK(c.rate == RUDI_RATE_1X);
        rudi_cfg_get(&p, NKIT + 1, &c);
        CHECK(c.rate == RUDI_RATE_2X);
        rudi_cfg_set(&p, 1, &c);
        CHECK(p.rudi[RX_RATE + 1] == RUDI_RATE_2X + 1 && (p.rsv[1] & RUDI_F_2X));
        c.rate = RUDI_RATE_3X;
        rudi_cfg_set(&p, 1, &c);
        CHECK(p.rudi[RX_RATE + 1] == RUDI_RATE_3X + 1 && !(p.rsv[1] & RUDI_F_2X));
        /* a build-3 stream (patterns 8 bytes shorter: no rate bytes, no break bytes) widened: build 3's bytes kept, the
         * rate bytes 0, the break's RUDI at its defaults */
        {
            enum { OLD3 = sizeof(pattern_t) - 8, ARR = 300 };
            static uint8_t raw[NPAT * sizeof(pattern_t) + ARR];
            pattern_t q;
            pattern_init(&q, 3, 4);
            q.rudi[RX_PRB0] = 0x3A;
            q.rsv[2] = 5;
            q.rsv[0] |= RUDI_F_2X;
            for (i = 0; i < NPAT; i++)
                memcpy(raw + i * OLD3, &q, OLD3);
            for (i = 0; i < ARR; i++)
                raw[NPAT * OLD3 + i] = (uint8_t)(i * 7);
            pattern_stream_widen(raw, OLD3, ARR);
            for (i = 0; i < NPAT; i++) {
                const pattern_t *w = (const pattern_t *)(raw + i * sizeof(pattern_t));
                CHECK(w->rudi[RX_PRB0] == 0x3A && w->rsv[2] == 5 && (w->rsv[0] & RUDI_F_2X));
                CHECK(w->rudi[RX_RATE] == 0 && w->rudi[RX_RATE + 3] == 0);
                rudi_cfg_get(w, 0, &c);
                CHECK(c.rate == RUDI_RATE_2X && c.prb_r == 3 && c.prb_l == 10);
                rudi_cfg_get(w, RUDI_BRK, &c);
                CHECK(c.rud == RUDI_DEF_RUD && c.r_trk == RUDI_DEF_BR && c.l_trk == RUDI_DEF_BL && !c.live &&
                      c.rate == RUDI_RATE_1X && c.prb_r == RUDI_PRB_MAX && c.prb_l == RUDI_PRB_MAX);
            }
            for (i = 0; i < ARR; i++)
                CHECK(raw[NPAT * sizeof(pattern_t) + i] == (uint8_t)(i * 7));
        }
        printf("  ok   rates 1.33X .. 4X (one rule, the knob order), the build-3 rate byte, widen 3 -> 4\n");
    }

    /* a project stream saved before rudi[8]: the patterns widened in place, the arrangement moved up whole */
    {
        enum { OLD = sizeof(pattern_t) - 16, ARR = 300 };
        static uint8_t raw[NPAT * sizeof(pattern_t) + ARR];
        uint8_t arr[ARR];
        pattern_t q[NPAT];
        uint32_t b;
        for (i = 0; i < NPAT; i++) {
            pattern_init(&q[i], (uint32_t)i, (uint32_t)i + 1);
            q[i].drum[0].hit[1][0] = 0x1010u + (uint32_t)i;
            q[i].drum[0].rsv[0] = (uint8_t)(i + 3);
            q[i].bass[1].step[5].note = (uint8_t)(40 + i);
            q[i].swing = (uint8_t)i;
            for (b = 0; b < OLD; b++)
                raw[i * OLD + b] = ((uint8_t *)&q[i])[b];
        }
        for (b = 0; b < ARR; b++)
            arr[b] = raw[NPAT * OLD + b] = (uint8_t)(b * 7 + 1);
        pattern_stream_widen(raw, OLD, ARR);
        for (i = 0; i < NPAT; i++) {
            const pattern_t *w = (const pattern_t *)(raw + i * sizeof(pattern_t));
            CHECK(!memcmp(w, &q[i], OLD));                /* the old bytes as they were */
            rudi_cfg_get(w, 0, &c);
            CHECK(c.rud == (i + 3) % RUDI_NUM && c.prb_r == RUDI_PRB_MAX && c.prb_l == RUDI_PRB_MAX && !c.pack);
            rudi_cfg_get(w, NKIT + 1, &c);
            CHECK(c.rud == RUDI_DEF_RUD && c.interval == RUDI_DEF_INT && !c.live && c.prb_r == RUDI_PRB_MAX);
        }
        CHECK(!memcmp(raw + NPAT * sizeof(pattern_t), arr, ARR));
        printf("  ok   widen: %d patterns of %d -> %d bytes\n", NPAT, (int)OLD, (int)sizeof(pattern_t));
    }

    /* build 9: RUDI on the break: the hands are slices; PRINT chops the bar into its 16ths with their slice pinned;
     * LIVE says the same from the generator; a build 4-8 stream (4 bytes shorter) keeps everything, the break at the
     * defaults */
    {
        static const int paradiddle[8] = {0, 1, 0, 0, 1, 0, 1, 1};   /* R L R R L R L L */
        rudi_cfg_t e;
        int slice;
        uint8_t prob;
        pattern_init(&p, 1, 2);
        rudi_cfg_get(&p, 0, &d);                                     /* the 909's, to compare after */
        rudi_cfg_get(&p, RUDI_BRK, &c);
        CHECK(c.rud == RUDI_DEF_RUD && c.r_trk == RUDI_DEF_BR && c.l_trk == RUDI_DEF_BL && !c.live && c.rate == RUDI_RATE_1X);
        CHECK(!rudi_live_brk(&p, 0, 0, 0, &slice, &prob));           /* LIVE off: the steps play as they are */
        c.r_trk = 7; c.l_trk = 0; c.rate = RUDI_RATE_2X; c.live = 1; c.prb_r = 9; c.prb_l = 2;
        rudi_cfg_set(&p, RUDI_BRK, &c);
        rudi_cfg_get(&p, RUDI_BRK, &e);
        CHECK(e.r_trk == 7 && e.l_trk == 0 && e.rate == RUDI_RATE_2X && e.live && e.prb_r == 9 && e.prb_l == 2);
        CHECK(p.brk.rsv[1] == 0x81 && (p.rudi[RX_BRK] & RUDI_BF_LIVE) && p.rudi[RX_BRK_PRB] == 0x92);
        rudi_cfg_get(&p, 0, &c);                                     /* the 909's own bytes untouched */
        CHECK(c.rud == d.rud && c.r_trk == d.r_trk && c.l_trk == d.l_trk && c.rate == d.rate && c.live == d.live &&
              c.prb_r == d.prb_r && c.prb_l == d.prb_l && c.pack == d.pack && c.accent == d.accent && c.start == d.start);
        rudi_cfg_get(&p, RUDI_BRK, &c);
        c.rate = RUDI_RATE_1X; c.prb_r = RUDI_PRB_MAX; c.prb_l = RUDI_PRB_MAX; c.live = 0;
        c.r_trk = RUDI_DEF_BR; c.l_trk = RUDI_DEF_BL;
        rudi_cfg_set(&p, RUDI_BRK, &c);
        p.brk.steps = 0x8421u;
        p.brk.slice[3] = 6;
        n = rudi_print(&p, RUDI_BRK, 5u);
        CHECK(n == 16 && p.brk.steps == 0xFFFFu);
        for (s = 0; s < 16; s++)
            CHECK(p.brk.slice[s] == (paradiddle[s & 7] ? 2 : 1));
        c.rate = RUDI_RATE_2X;
        rudi_cfg_set(&p, RUDI_BRK, &c);
        n = rudi_print(&p, RUDI_BRK, 5u);
        CHECK(n == 8 && p.brk.steps == 0x5555u);
        for (s = 0; s < 16; s++)
            CHECK(p.brk.slice[s] == (s & 1 ? 0 : paradiddle[(s >> 1) & 7] ? 2 : 1));
        c.prb_l = 0;                                                 /* the L hand never: its steps stay off */
        rudi_cfg_set(&p, RUDI_BRK, &c);
        n = rudi_print(&p, RUDI_BRK, 5u);
        CHECK(n == 4 && p.brk.steps == 0x0451u);                     /* R L R R L R L L at 2X: R on 1, 5, 7, 11 */
        c.prb_l = RUDI_PRB_MAX; c.live = 1;
        rudi_cfg_set(&p, RUDI_BRK, &c);
        for (s = 0; s < 16; s++) {
            CHECK(rudi_live_brk(&p, s, 0, 0, &slice, &prob));
            CHECK(slice == (s & 1 ? -1 : paradiddle[(s >> 1) & 7] ? 1 : 0));
        }
        CHECK(rudi_live_brk(&p, 2, 0, 0, &slice, &prob) && prob == RUDI_PRB_MAX);
        {
            enum { OLD8 = sizeof(pattern_t) - 4, ARR = 300 };
            static uint8_t raw[NPAT * sizeof(pattern_t) + ARR];
            pattern_t q;
            pattern_init(&q, 3, 4);
            q.rudi[RX_PRB0] = 0x3A;
            q.rudi[RX_RATE + 1] = RUDI_RATE_3X + 1;
            q.rsv[2] = 5;
            q.brk.steps = 0x00FFu;
            q.brk.slice[0] = 5;
            q.brk.rsv[0] = 0x77;                                     /* stale bytes a build 4-8 unit never used */
            q.brk.rsv[1] = 0x77;
            for (i = 0; i < NPAT; i++)
                memcpy(raw + i * OLD8, &q, OLD8);
            for (i = 0; i < ARR; i++)
                raw[NPAT * OLD8 + i] = (uint8_t)(i * 7);
            pattern_stream_widen(raw, OLD8, ARR);
            for (i = 0; i < NPAT; i++) {
                const pattern_t *w = (const pattern_t *)(raw + i * sizeof(pattern_t));
                CHECK(w->rudi[RX_PRB0] == 0x3A && w->rsv[2] == 5 && w->rudi[RX_RATE + 1] == RUDI_RATE_3X + 1);
                CHECK(w->brk.steps == 0x00FFu && w->brk.slice[0] == 5);
                rudi_cfg_get(w, 1, &c);
                CHECK(c.rate == RUDI_RATE_3X);
                rudi_cfg_get(w, RUDI_BRK, &c);
                CHECK(c.rud == RUDI_DEF_RUD && c.r_trk == RUDI_DEF_BR && c.l_trk == RUDI_DEF_BL && !c.live &&
                      c.rate == RUDI_RATE_1X && c.prb_r == RUDI_PRB_MAX && c.prb_l == RUDI_PRB_MAX);
            }
            for (i = 0; i < ARR; i++)
                CHECK(raw[NPAT * sizeof(pattern_t) + i] == (uint8_t)(i * 7));
        }
        printf("  ok   build 9: the break's hands are slices, PRINT chops, LIVE, widen 8 -> 9\n");
    }

    /* build 10: a print makes the part as long as the sticking needs; LIVE carries the sticking across the bars */
    {
        rudi_step_t rs;
        rudi_pack_t packs[RUDI_NPARTS];
        int j;
        CHECK(rudi_fit_len(12, RUDI_RATE_2X, 16) == 24);                 /* Triple Stroke Roll at 2X: 24 steps */
        CHECK(rudi_fit_len(12, RUDI_RATE_1X, 16) == 24);
        CHECK(rudi_fit_len(8, RUDI_RATE_1X, 16) == 16);                  /* a paradiddle divides: unchanged */
        CHECK(rudi_fit_len(8, RUDI_RATE_15X, 16) == 24);                 /* 1.5X: 12-step cycle */
        CHECK(rudi_fit_len(8, RUDI_RATE_3X, 16) == 24);
        CHECK(rudi_fit_len(8, RUDI_RATE_133X, 16) == 32);                /* 1.33X: 3 stickings in 32 steps */
        CHECK(rudi_fit_len(12, RUDI_RATE_2X, 64) == 48);                 /* past 64: the largest that fits */
        CHECK(rudi_fit_len(24, RUDI_RATE_4X, 16) == 16);                 /* one cycle longer than 64: as it was */
        CHECK(rudi_fit_len(12, RUDI_RATE_1X, 24) == 24);
        for (j = 0; j < RUDI_NPARTS; j++)
            rudi_pack_defaults(&packs[j]);
        for (j = 0; j < RUDI_PACK; j++)
            packs[0].slot[j] = 5;
        pattern_init(&p, 1, 2);
        rudi_cfg_get(&p, 0, &c);
        c.rud = 5;                                                       /* #6 Triple Stroke Roll: R R R L L L R R R L L L */
        c.live = 1;
        rudi_cfg_set(&p, 0, &c);
        CHECK(rudi_get(5)->nHits == 12);
        CHECK(rudi_live(&p, 0, 0, 0, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);          /* bar 1 step 1: R */
        CHECK(rudi_live(&p, 0, 3, 0, 0, &rs) && rs.hits == 1u << RUDI_DEF_L);
        CHECK(rudi_live(&p, 0, 0, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_L);          /* bar 2 step 1: hit 17 = L */
        CHECK(rudi_live(&p, 0, 2, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);          /* hit 19 = R */
        CHECK(rudi_live(&p, 0, 0, 3, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);          /* bar 4 = hit 49: back on R */
        c.rate = RUDI_RATE_2X;
        rudi_cfg_set(&p, 0, &c);
        CHECK(rudi_live(&p, 0, 0, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);          /* 2X: 8 hits a bar; hit 9 = R */
        CHECK(rudi_live(&p, 0, 2, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_L);          /* hit 10 = L */
        c.pack = 1;                                                      /* a pack on: each pass starts fresh */
        rudi_cfg_set(&p, 0, &c);
        CHECK(rudi_live(&p, 0, 0, 1, packs, &rs) && rs.hits == 1u << RUDI_DEF_R);
        CHECK(rudi_live(&p, 0, 2, 1, packs, &rs) && rs.hits == 1u << RUDI_DEF_R);
        c.pack = 0;
        rudi_cfg_set(&p, 0, &c);
        printf("  ok   build 10: the print fits the length, LIVE carries on\n");
    }

    /* build 11: FIT, a switch on each part: off, a print stays within the length and LIVE starts the sticking over
     * every bar (the one-bar feel of builds 3-9); on, build 10's way. Stored off in rudi[RX_NOFIT], bit = part, so
     * every older pattern reads FIT on; the break's rudi_brk_defaults clears it */
    {
        rudi_step_t rs;
        bstep_t st, s0;
        uint8_t pr;
        int part, sl;
        pattern_init(&p, 1, 2);
        CHECK(p.rudi[RX_NOFIT] == 0);
        for (part = 0; part < RUDI_NPARTS; part++) {
            rudi_cfg_get(&p, part, &c);
            CHECK(c.fit);
        }
        rudi_cfg_get(&p, 1, &c);
        c.rud = 5; c.rate = RUDI_RATE_2X; c.fit = 0;                     /* the 808's Triple Stroke Roll at 2X, FIT off */
        rudi_cfg_set(&p, 1, &c);
        CHECK(p.rudi[RX_NOFIT] == 0x02);
        rudi_cfg_get(&p, 0, &d);
        CHECK(d.fit && d.rate == RUDI_RATE_1X);                          /* the 909's own bit untouched */
        rudi_cfg_get(&p, 1, &d);
        CHECK(!d.fit && d.rud == 5 && d.rate == RUDI_RATE_2X);
        n = rudi_print(&p, 1, 1u);                                       /* 16 steps hold 8 hits: 5 R + 3 L, as before build 10 */
        CHECK(n == 8 && p.drum[1].len == 16);
        CHECK(sm_get(p.drum[1].hit[RUDI_DEF_R], 0) && sm_get(p.drum[1].hit[RUDI_DEF_R], 2) && sm_get(p.drum[1].hit[RUDI_DEF_R], 4) &&
              sm_get(p.drum[1].hit[RUDI_DEF_L], 6) && sm_get(p.drum[1].hit[RUDI_DEF_L], 8) && sm_get(p.drum[1].hit[RUDI_DEF_L], 10) &&
              sm_get(p.drum[1].hit[RUDI_DEF_R], 12) && sm_get(p.drum[1].hit[RUDI_DEF_R], 14));
        CHECK(!sm_get(p.drum[1].hit[RUDI_DEF_L], 0) && !sm_get(p.drum[1].hit[RUDI_DEF_R], 6) && !sm_get(p.drum[1].hit[RUDI_DEF_L], 14));
        c.live = 1;                                                      /* LIVE, FIT off: bar 2 starts over on R */
        rudi_cfg_set(&p, 1, &c);
        CHECK(rudi_live(&p, 1, 0, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);
        CHECK(rudi_live(&p, 1, 2, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);
        CHECK(rudi_live(&p, 1, 6, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_L);
        c.fit = 1;                                                       /* FIT on again: bar 2 goes on with hit 9 = R, 10 = L */
        rudi_cfg_set(&p, 1, &c);
        CHECK(p.rudi[RX_NOFIT] == 0);
        CHECK(rudi_live(&p, 1, 0, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_R);
        CHECK(rudi_live(&p, 1, 2, 1, 0, &rs) && rs.hits == 1u << RUDI_DEF_L);
        c.live = 0; c.fit = 0;
        rudi_cfg_set(&p, 1, &c);
        /* a 303, FIT off: the paradiddle at 1.5X stays in 16 steps (11 hits); FIT on, 24 (16 hits) */
        rudi_cfg_get(&p, NKIT + 1, &c);
        c.rate = RUDI_RATE_15X; c.fit = 0;
        rudi_cfg_set(&p, NKIT + 1, &c);
        CHECK(p.rudi[RX_NOFIT] == 0x0A);
        n = rudi_print(&p, NKIT + 1, 1u);
        CHECK(n == 11 && p.bass[1].len == 16);
        c.fit = 1;
        rudi_cfg_set(&p, NKIT + 1, &c);
        n = rudi_print(&p, NKIT + 1, 1u);
        CHECK(n == 16 && p.bass[1].len == 24);
        c.live = 1; c.rud = 5; c.rate = RUDI_RATE_1X;                    /* LIVE on the 303, 12 hits in 16 steps */
        rudi_cfg_set(&p, NKIT + 1, &c);
        p.bass[1].len = 16;
        CHECK(rudi_live_bass(&p, 1, 0, 0, 0, &s0, &pr) && bstep_gate(&s0) == G_NOTE);     /* bar 1: R = the root */
        CHECK(rudi_live_bass(&p, 1, 0, 1, 0, &st, &pr) && st.note != s0.note);            /* bar 2 carries: hit 17 = L, a fifth up */
        c.fit = 0;
        rudi_cfg_set(&p, NKIT + 1, &c);
        CHECK(rudi_live_bass(&p, 1, 0, 1, 0, &st, &pr) && st.note == s0.note);            /* FIT off: bar 2 starts over on R */
        /* the break: FIT governs LIVE's carry (its print is one bar either way) */
        rudi_cfg_get(&p, RUDI_BRK, &c);
        c.rud = 5; c.live = 1;
        rudi_cfg_set(&p, RUDI_BRK, &c);
        CHECK(c.fit);
        CHECK(rudi_live_brk(&p, 0, 0, 0, &sl, &pr) && sl == RUDI_DEF_BR);                /* bar 1: R = slice 1 */
        CHECK(rudi_live_brk(&p, 0, 1, 0, &sl, &pr) && sl == RUDI_DEF_BL);                /* bar 2 carries: hit 17 = L */
        c.fit = 0;
        rudi_cfg_set(&p, RUDI_BRK, &c);
        CHECK(p.rudi[RX_NOFIT] == 0x1A);
        CHECK(rudi_live_brk(&p, 0, 1, 0, &sl, &pr) && sl == RUDI_DEF_BR);                /* FIT off: bar 2 starts over */
        rudi_brk_defaults(&p);
        CHECK(p.rudi[RX_NOFIT] == 0);
        printf("  ok   build 11: FIT, the switch between the one-bar way and the fit\n");
    }

    /* DEAL: in range, and not one rudiment every time */
    {
        int seen[RUDI_NUM] = {0}, distinct = 0;
        for (i = 0; i < 2000; i++) {
            int r = rudi_deal((uint32_t)i * 37u + 11u);
            CHECK(r >= 0 && r < RUDI_NUM);
            if (!seen[r]++)
                distinct++;
        }
        CHECK(distinct > RUDI_NUM / 2);
        printf("  ok   deal: %d of %d rudiments in 2000 draws\n", distinct, RUDI_NUM);
    }
    if (fails) {
        printf("rudi_test: %d FAILED\n", fails);
        return 1;
    }
    printf("rudi_test: all ok\n");
    return 0;
}
