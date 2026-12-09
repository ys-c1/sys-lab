#include "opool.h"
#include <stdlib.h>
#include <string.h>

int opool_init(OPool *p, uint32_t cap) {
    if (!p || cap == 0) return -1;
    p->slots = (OSlot *)calloc(cap, sizeof(OSlot));
    if (!p->slots) return -2;
    p->cap = cap; p->used = 0;
    return 0;
}

int opool_acquire(OPool *p, uint32_t *idx, uint64_t *gen) {
    if (!p || !p->slots) return -1;
    for (uint32_t i = 0; i < p->cap; ++i) {
        if (!p->slots[i].used) {
            p->slots[i].used = 1;
            p->slots[i].gen++;
            p->used++;
            if (idx) *idx = i;
            if (gen) *gen = p->slots[i].gen;
            return 0;
        }
    }
    return 1;
}

int opool_release(OPool *p, uint32_t idx, uint64_t gen) {
    if (!p || !p->slots || idx >= p->cap) return -1;
    if (!p->slots[idx].used) return -2;
    if (p->slots[idx].gen != gen) return -3;
    p->slots[idx].used = 0;
    p->used--;
    return 0;
}

void opool_free(OPool *p) { if (p) { free(p->slots); p->slots = NULL; } }
