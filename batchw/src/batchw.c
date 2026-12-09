#include "batchw.h"
#include <string.h>

int bw_init(BatchW *b, char *buf, uint32_t cap) {
    if (!b || !buf || cap == 0) return -1;
    b->buf = buf; b->cap = cap; b->len = 0; b->flushed = 0; b->bytes = 0;
    return 0;
}

int bw_add(BatchW *b, const char *s, uint32_t len) {
    if (!b || !s || len == 0) return -1;
    if (b->len + len > b->cap) {
        if (bw_flush(b) != 0) return -2;
    }
    if (b->len + len > b->cap) return -3;
    memcpy(b->buf + b->len, s, len);
    b->len += len;
    return 0;
}

int bw_flush(BatchW *b) {
    if (!b) return -1;
    b->bytes += b->len;
    b->len = 0;
    b->flushed++;
    return 0;
}

uint64_t bw_bytes(const BatchW *b) { return b ? b->bytes : 0; }
