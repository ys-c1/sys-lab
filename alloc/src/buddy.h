#ifndef BUDDY_H
#define BUDDY_H
#include <stdint.h>
#define BUDDY_MAX_ORDER 12
typedef struct {
    unsigned char *pool;
    uint64_t size;
    uint32_t min_order;
    uint64_t free_bytes;
    uint64_t alloc_bytes;
    uint32_t bitmap[BUDDY_MAX_ORDER + 1][64];
} Buddy;
int buddy_init(Buddy *b, void *pool, uint64_t size, uint32_t min_order);
void *buddy_alloc(Buddy *b, uint32_t order);
int buddy_free(Buddy *b, void *p, uint32_t order);
uint64_t buddy_free_bytes(const Buddy *b);
double buddy_fragmentation(const Buddy *b);
#endif
