#ifndef DBLBUF_H
#define DBLBUF_H
#include <stdint.h>
typedef struct {
    unsigned char *a;
    unsigned char *b;
    uint32_t cap;
    int active;
    uint32_t alen;
    uint32_t blen;
} DblBuf;
int db_init(DblBuf *d, unsigned char *a, unsigned char *b, uint32_t cap);
int db_write(DblBuf *d, const unsigned char *src, uint32_t len);
int db_swap(DblBuf *d);
uint32_t db_pending(const DblBuf *d);
#endif
