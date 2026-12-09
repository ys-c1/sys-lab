#ifndef OPOOL_H
#define OPOOL_H
#include <stdint.h>
typedef struct { uint64_t gen; int used; } OSlot;
typedef struct { OSlot *slots; uint32_t cap; uint32_t used; } OPool;
int opool_init(OPool *p, uint32_t cap);
int opool_acquire(OPool *p, uint32_t *idx, uint64_t *gen);
int opool_release(OPool *p, uint32_t idx, uint64_t gen);
void opool_free(OPool *p);
#endif
