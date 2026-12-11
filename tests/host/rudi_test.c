/* SPDX-License-Identifier: GPL-3.0-only */
/* RUDI (seq/rudi.c): the table is sound, the settings round-trip through the pattern's spare bytes, and PRINT writes
 * the sticking as promised: the hands' rows, the accents, 2X, START, REPLACE / ADD, the loop to the part's length. */
#include <stdio.h>
#include <string.h>
#include "seq/rudi.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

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
    CHECK(!c.rate2x && c.accent && !c.add && !c.start);
    memset(&p.drum[1].rsv, 0, 2);                         /* a project saved before RUDI: zeros */
    p.rsv[1] = 0;
    rudi_cfg_get(&p, 1, &c);
    CHECK(c.rud == 0 && c.r_trk == RUDI_DEF_R && c.l_trk == RUDI_DEF_L && c.accent);
    c.rud = RUDI_NUM - 1; c.r_trk = NDRUM - 1; c.l_trk = 0; c.rate2x = 1; c.accent = 0; c.add = 1; c.start = 15;
    rudi_cfg_set(&p, 1, &c);
    rudi_cfg_get(&p, 1, &d);
    CHECK(!memcmp(&c, &d, sizeof c));
    rudi_cfg_get(&p, 0, &d);                              /* the other kit's untouched */
    CHECK(d.rud == RUDI_DEF_RUD && d.r_trk == RUDI_DEF_R);
    c.rud = 7; c.r_trk = 0; c.l_trk = NDRUM - 1; c.rate2x = 0; c.accent = 1; c.add = 0; c.start = 0;
    rudi_cfg_set(&p, 1, &c);
    rudi_cfg_get(&p, 1, &d);
    CHECK(!memcmp(&c, &d, sizeof c));
    printf("  ok   settings round-trip\n");

    /* PRINT: Single Paradiddle (R L R R  L R L L, accents on hits 1 and 5) onto SD / RS, 16 steps */
    pattern_init(&p, 1, 2);
    n = rudi_print(&p, 0);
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
    n = rudi_print(&p, 0);
    CHECK(n == 16);
    for (s = 0; s < 16; s++) {
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], s) == (s % 2 == 0));
        CHECK(sm_get(p.drum[0].hit[RUDI_DEF_L], s) == (s % 2 == 1));
    }
    CHECK(sm_get(p.drum[0].hit[0], 3));
    CHECK(sm_get(p.drum[0].accent, 0));                   /* accents are never cleared by a print */
    c.add = 1; c.rud = RUDI_DEF_RUD;
    rudi_cfg_set(&p, 0, &c);
    rudi_print(&p, 0);
    CHECK(row_count(p.drum[0].hit[RUDI_DEF_R], 16) == 8 + 4);   /* the roll's 8 and the paradiddle's new 4 (L steps 1, 5, 9, 13 stay) */
    CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], 3));
    printf("  ok   replace / add\n");

    /* 2X: a hit every second step; START: from that step; 64 steps: the loop fills them */
    pattern_init(&p, 1, 2);
    rudi_cfg_get(&p, 0, &c);
    c.rate2x = 1;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0);
    CHECK(n == 8);
    CHECK(sm_get(p.drum[0].hit[RUDI_DEF_R], 0) && !sm_get(p.drum[0].hit[RUDI_DEF_R], 1) && sm_get(p.drum[0].hit[RUDI_DEF_L], 2));
    c.rate2x = 0; c.start = 4;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0);
    CHECK(n == 12);
    CHECK(!sm_get(p.drum[0].hit[RUDI_DEF_R], 0) && !sm_get(p.drum[0].hit[RUDI_DEF_L], 3) && sm_get(p.drum[0].hit[RUDI_DEF_R], 4));
    c.start = 0;
    rudi_cfg_set(&p, 0, &c);
    p.drum[0].len = 64;
    n = rudi_print(&p, 0);
    CHECK(n == 64);
    CHECK(sm_get(p.drum[0].hit[RUDI_DEF_L], 63) && sm_get(p.drum[0].hit[RUDI_DEF_R], 61));
    p.drum[0].len = 3;                                    /* a short part: 3 hits */
    n = rudi_print(&p, 0);
    CHECK(n == 3);
    printf("  ok   2X, start, lengths\n");

    /* the same track for both hands: one row, every hit */
    pattern_init(&p, 1, 2);
    rudi_cfg_get(&p, 0, &c);
    c.l_trk = c.r_trk;
    rudi_cfg_set(&p, 0, &c);
    n = rudi_print(&p, 0);
    CHECK(n == 16 && row_count(p.drum[0].hit[RUDI_DEF_R], 16) == 16);

    /* every rudiment prints without a fault, on both kits, every rate */
    for (i = 0; i < RUDI_NUM; i++) {
        pattern_init(&p, 1, 2);
        c.rud = (uint8_t)i; c.r_trk = 1; c.l_trk = 5; c.rate2x = (uint8_t)(i & 1); c.accent = 1; c.add = 0; c.start = (uint8_t)(i & 15);
        rudi_cfg_set(&p, i & 1, &c);
        n = rudi_print(&p, i & 1);
        CHECK(n >= 0 && n <= 16);
    }
    /* LIVE: off, the rows play; on, the hands' tracks come from the generator: the paradiddle step by step, its
     * accents, 2X's gaps, START's silence before, and nothing written */
    {
        uint32_t mask, hits;
        int acc;
        pattern_init(&p, 1, 2);
        CHECK(!rudi_live(&p, 0, 0, &mask, &hits, &acc) && !mask && !hits);
        rudi_cfg_get(&p, 0, &c);
        c.live = 1;
        rudi_cfg_set(&p, 0, &c);
        rudi_cfg_get(&p, 0, &d);
        CHECK(d.live == 1 && d.rud == RUDI_DEF_RUD);
        CHECK(!rudi_live(&p, 1, 0, &mask, &hits, &acc));         /* the other kit: off */
        for (s = 0; s < 64; s++) {
            static const uint8_t R[8] = {1, 0, 1, 1, 0, 1, 0, 0};
            CHECK(rudi_live(&p, 0, s, &mask, &hits, &acc) == 1);
            CHECK(mask == (1u << RUDI_DEF_R | 1u << RUDI_DEF_L));
            CHECK(hits == (R[s % 8] ? 1u << RUDI_DEF_R : 1u << RUDI_DEF_L));
            CHECK(acc == (s % 4 == 0));
        }
        for (i = 0; i < NDRUM; i++)
            CHECK(!sm_any(p.drum[0].hit[i]));                     /* nothing written */
        c.rate2x = 1;
        rudi_cfg_set(&p, 0, &c);
        CHECK(rudi_live(&p, 0, 0, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_R);
        CHECK(rudi_live(&p, 0, 1, &mask, &hits, &acc) && !hits);
        CHECK(rudi_live(&p, 0, 2, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_L);
        c.rate2x = 0; c.start = 4; c.accent = 0;
        rudi_cfg_set(&p, 0, &c);
        CHECK(rudi_live(&p, 0, 3, &mask, &hits, &acc) && !hits && mask);
        CHECK(rudi_live(&p, 0, 4, &mask, &hits, &acc) && hits == 1u << RUDI_DEF_R && !acc);
        c.start = 0; c.rud = 3;                                   /* Multiple Bounce Roll: 2 hits, both hands */
        c.r_trk = c.l_trk = 0;
        rudi_cfg_set(&p, 0, &c);
        CHECK(rudi_live(&p, 0, 0, &mask, &hits, &acc) && mask == 1u && hits == 1u);
        CHECK(rudi_live(&p, 0, 1, &mask, &hits, &acc) && hits == 1u);
        printf("  ok   live\n");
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
