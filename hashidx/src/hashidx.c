#include "hashidx.h"
#include <stdlib.h>
#include <string.h>

int hidx_init(HashIdx *h, uint64_t cap) {
    if (!h || cap < 8) return -1;
    h->ents = (HEnt *)calloc(cap, sizeof(HEnt));
    if (!h->ents) return -2;
    h->cap = cap; h->n = 0;
    return 0;
}

void hidx_free(HashIdx *h) { if (h) { free(h->ents); h->ents = NULL; } }

static uint64_t probe(uint64_t k, uint64_t i, uint64_t cap) {
    return (k * 11400714819323198485ull + i) % cap;
}

int hidx_put(HashIdx *h, uint64_t k, uint64_t v) {
    if (!h || !h->ents) return -1;
    if (h->n * 2 >= h->cap) return -2;
    for (uint64_t i = 0; i < h->cap; ++i) {
        HEnt *e = &h->ents[probe(k, i, h->cap)];
        if (e->state != 1) { e->key = k; e->val = v; e->state = 1; h->n++; return 0; }
        if (e->key == k) { e->val = v; return 0; }
    }
    return -3;
}

int hidx_get(const HashIdx *h, uint64_t k, uint64_t *v) {
    if (!h || !h->ents) return -1;
    for (uint64_t i = 0; i < h->cap; ++i) {
        const HEnt *e = &h->ents[probe(k, i, h->cap)];
        if (e->state == 0) return 1;
        if (e->state == 1 && e->key == k) { if (v) *v = e->val; return 0; }
    }
    return 1;
}

int hidx_del(HashIdx *h, uint64_t k) {
    if (!h || !h->ents) return -1;
    for (uint64_t i = 0; i < h->cap; ++i) {
        HEnt *e = &h->ents[probe(k, i, h->cap)];
        if (e->state == 0) return 1;
        if (e->state == 1 && e->key == k) { e->state = 2; h->n--; return 0; }
    }
    return 1;
}
