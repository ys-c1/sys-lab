#ifndef HASHIDX_H
#define HASHIDX_H
#include <stdint.h>
typedef struct { uint64_t key; uint64_t val; int state; } HEnt;
typedef struct { HEnt *ents; uint64_t cap; uint64_t n; } HashIdx;
int hidx_init(HashIdx *h, uint64_t cap);
void hidx_free(HashIdx *h);
int hidx_put(HashIdx *h, uint64_t k, uint64_t v);
int hidx_get(const HashIdx *h, uint64_t k, uint64_t *v);
int hidx_del(HashIdx *h, uint64_t k);
#endif
