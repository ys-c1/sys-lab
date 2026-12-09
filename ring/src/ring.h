#ifndef RING_H
#define RING_H
#include <stdint.h>
typedef struct { uint64_t *buf; uint32_t cap; uint32_t mask; uint64_t head, tail; } Ring;
int ring_init(Ring *r, uint32_t cap);
int ring_push(Ring *r, uint64_t v);
int ring_pop(Ring *r, uint64_t *out);
void ring_free(Ring *r);
#endif
