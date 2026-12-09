#include "ring.h"
#include <stdlib.h>

int ring_init(Ring *r, uint32_t cap) {
    if (!r || cap < 2) return -1;
    r->buf = (uint64_t *)malloc(sizeof(uint64_t) * cap);
    if (!r->buf) return -2;
    r->cap = cap; r->mask = cap - 1; r->head = r->tail = 0;
    return 0;
}

int ring_push(Ring *r, uint64_t v) {
    if (!r) return -1;
    if (r->head - r->tail >= r->cap) return 1;
    r->buf[r->head & r->mask] = v;
    __atomic_store_n(&r->head, r->head + 1, __ATOMIC_RELEASE);
    return 0;
}

int ring_pop(Ring *r, uint64_t *out) {
    if (!r) return -1;
    if (__atomic_load_n(&r->head, __ATOMIC_ACQUIRE) == r->tail) return 1;
    if (out) *out = r->buf[r->tail & r->mask];
    r->tail++;
    return 0;
}

void ring_free(Ring *r) { if (r) { free(r->buf); r->buf = NULL; } }
