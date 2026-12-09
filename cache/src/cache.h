#ifndef CACHE_H
#define CACHE_H
#include <stdint.h>
typedef struct Block { uint64_t id; int dirty; uint64_t tick; struct Block *prev, *next; } Block;
typedef struct {
    Block *blocks; uint32_t cap; uint32_t used;
    Block *head; Block *tail;
    uint64_t hits, misses, dirty_bytes; uint32_t block_size;
} Cache;
int cache_init(Cache *c, uint32_t cap, uint32_t block_size);
int cache_access(Cache *c, uint64_t id, int write);
uint64_t cache_dirty_bytes(const Cache *c);
double cache_hit_ratio(const Cache *c);
int cache_flush(Cache *c);
void cache_free(Cache *c);
#endif
