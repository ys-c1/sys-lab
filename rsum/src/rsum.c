#include "rsum.h"

void rsum_init(RSum *r) { if (r) { r->sum = 0; r->base = 0; } }

void rsum_reset(RSum *r, const unsigned char *data, uint32_t len) {
    if (!r || !data) return;
    r->sum = 0;
    for (uint32_t i = 0; i < len; ++i) r->sum += data[i];
    r->base = len;
}

void rsum_roll(RSum *r, unsigned char out, unsigned char in, uint32_t len) {
    if (!r) return;
    r->sum = r->sum - out + in;
    (void)len;
}

uint32_t rsum_value(const RSum *r) { return r ? r->sum : 0; }
