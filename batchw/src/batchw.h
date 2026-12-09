#ifndef BATCHW_H
#define BATCHW_H
#include <stdint.h>
typedef struct { char *buf; uint32_t cap; uint32_t len; uint32_t flushed; uint64_t bytes; } BatchW;
int bw_init(BatchW *b, char *buf, uint32_t cap);
int bw_add(BatchW *b, const char *s, uint32_t len);
int bw_flush(BatchW *b);
uint64_t bw_bytes(const BatchW *b);
#endif
