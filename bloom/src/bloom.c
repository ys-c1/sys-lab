#include "bloom.h"
#include <stdlib.h>
#include <string.h>

int bloom_init(Bloom *b, uint64_t nbits, uint32_t hashes) {
    if (!b || nbits == 0 || hashes == 0) return -1;
    b->bits = (unsigned char *)calloc((nbits + 7) / 8, 1);
    if (!b->bits) return -2;
    b->nbits = nbits;
    b->hashes = hashes;
    return 0;
}

void bloom_free(Bloom *b) { if (b) { free(b->bits); b->bits = NULL; } }

static uint64_t h1(const char *s) {
    uint64_t h = 1469598103934665603ull;
    while (*s) { h ^= (unsigned char)*s++; h *= 1099511628211ull; }
    return h;
}

int bloom_add(Bloom *b, const char *key) {
    if (!b || !key || !b->bits) return -1;
    uint64_t h = h1(key);
    for (uint32_t i = 0; i < b->hashes; ++i) {
        uint64_t idx = (h + i * 0x9E3779B97F4A7C15ull) % b->nbits;
        b->bits[idx >> 3] |= (unsigned char)(1u << (idx & 7));
    }
    return 0;
}

int bloom_maybe(const Bloom *b, const char *key) {
    if (!b || !key || !b->bits) return -1;
    uint64_t h = h1(key);
    for (uint32_t i = 0; i < b->hashes; ++i) {
        uint64_t idx = (h + i * 0x9E3779B97F4A7C15ull) % b->nbits;
        if (!(b->bits[idx >> 3] & (1u << (idx & 7)))) return 0;
    }
    return 1;
}
