#include "buddy.h"
#include <stdlib.h>
#include <string.h>

int buddy_init(Buddy *b, void *pool, uint64_t size, uint32_t page_shift) {
    if (!b || !pool || size == 0 || page_shift < 12 || page_shift > 20) return -1;
    uint64_t ps = (uint64_t)1 << page_shift;
    if (size % ps != 0) return -2;
    memset(b, 0, sizeof(*b));
    b->pool = (unsigned char *)pool;
    b->page_size = ps;
    b->pages = size / ps;
    b->used = (unsigned char *)calloc(b->pages, 1);
    if (!b->used) return -3;
    b->free_pages = b->pages;
    b->alloc_bytes = 0;
    return 0;
}

static uint64_t find_run(Buddy *b, uint32_t run) {
    uint64_t streak = 0;
    for (uint64_t i = 0; i < b->pages; ++i) {
        if (b->used[i]) { streak = 0; continue; }
        if (++streak == run) return i + 1 - run;
    }
    return (uint64_t)-1;
}

void *buddy_alloc(Buddy *b, uint32_t order) {
    if (!b || !b->used) return NULL;
    uint64_t run = (uint64_t)1 << order;
    if (run > b->pages || run > b->free_pages) return NULL;
    uint64_t at = find_run(b, (uint32_t)run);
    if (at == (uint64_t)-1) return NULL;
    for (uint64_t i = 0; i < run; ++i) b->used[at + i] = 1;
    b->free_pages -= run;
    b->alloc_bytes += run * b->page_size;
    return b->pool + at * b->page_size;
}

int buddy_free(Buddy *b, void *p, uint32_t order) {
    if (!b || !p || !b->used) return -1;
    unsigned char *q = (unsigned char *)p;
    if (q < b->pool || q >= b->pool + b->pages * b->page_size) return -2;
    uint64_t off = (uint64_t)(q - b->pool);
    if (off % b->page_size != 0) return -3;
    uint64_t at = off / b->page_size;
    uint64_t run = (uint64_t)1 << order;
    if (at + run > b->pages) return -4;
    for (uint64_t i = 0; i < run; ++i) b->used[at + i] = 0;
    b->free_pages += run;
    b->alloc_bytes -= run * b->page_size;
    return 0;
}

uint64_t buddy_free_bytes(const Buddy *b) {
    return b ? b->free_pages * b->page_size : 0;
}

double buddy_fragmentation(const Buddy *b) {
    if (!b || b->free_pages == 0) return 0.0;
    uint64_t best = 0, cur = 0;
    for (uint64_t i = 0; i < b->pages; ++i) {
        if (b->used[i]) { cur = 0; continue; }
        if (++cur > best) best = cur;
    }
    return 1.0 - (double)best / (double)b->free_pages;
}
