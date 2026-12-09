#include "dblbuf.h"
#include <string.h>

int db_init(DblBuf *d, unsigned char *a, unsigned char *b, uint32_t cap) {
    if (!d || !a || !b || cap == 0) return -1;
    d->a = a; d->b = b; d->cap = cap; d->active = 0; d->alen = d->blen = 0;
    return 0;
}

static unsigned char *cur(DblBuf *d, uint32_t **len) {
    if (d->active == 0) { *len = &d->alen; return d->a; }
    *len = &d->blen;
    return d->b;
}

int db_write(DblBuf *d, const unsigned char *src, uint32_t len) {
    if (!d || !src || len == 0) return -1;
    uint32_t *l = NULL;
    unsigned char *buf = cur(d, &l);
    if (*l + len > d->cap) return -2;
    memcpy(buf + *l, src, len);
    *l += len;
    return 0;
}

int db_swap(DblBuf *d) {
    if (!d) return -1;
    d->active = d->active ? 0 : 1;
    if (d->active == 0) d->alen = 0; else d->blen = 0;
    return 0;
}

uint32_t db_pending(const DblBuf *d) {
    if (!d) return 0;
    return d->active ? d->blen : d->alen;
}
