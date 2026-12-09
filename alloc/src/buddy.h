#ifndef BUDDY_H
#define BUDDY_H
#include <stdint.h>
typedef struct {
    unsigned char *pool;
    unsigned char *used;
    uint64_t pages;
    uint64_t page_size;
    uint64_t free_pages;
    uint64_t alloc_bytes;
} Buddy;
int buddy_init(Buddy *b, void *pool, uint64_t size, uint32_t page_shift);
void *buddy_alloc(Buddy *b, uint32_t order);
int buddy_free(Buddy *b, void *p, uint32_t order);
uint64_t buddy_free_bytes(const Buddy *b);
double buddy_fragmentation(const Buddy *b);
#endif
