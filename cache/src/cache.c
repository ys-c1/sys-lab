#include "cache.h"
#include <stdlib.h>
#include <string.h>

static void unlink_block(Cache *c, Block *b) {
    if (b->prev) b->prev->next = b->next; else c->head = b->next;
    if (b->next) b->next->prev = b->prev; else c->tail = b->prev;
    b->prev = b->next = NULL;
}

static void push_front(Cache *c, Block *b) {
    b->prev = NULL; b->next = c->head;
    if (c->head) c->head->prev = b;
    c->head = b;
    if (!c->tail) c->tail = b;
}

int cache_init(Cache *c, uint32_t cap, uint32_t block_size) {
    if (!c || cap == 0 || block_size == 0) return -1;
    c->blocks = (Block *)calloc(cap, sizeof(Block));
    if (!c->blocks) return -2;
    for (uint32_t i = 0; i < cap; ++i) c->blocks[i].id = (uint64_t)-1;
    c->cap = cap; c->used = 0; c->head = c->tail = NULL;
    c->hits = c->misses = c->dirty_bytes = 0;
    c->block_size = block_size;
    return 0;
}

static Block *find(Cache *c, uint64_t id) {
    for (uint32_t i = 0; i < c->used; ++i) if (c->blocks[i].id == id) return &c->blocks[i];
    return NULL;
}

int cache_access(Cache *c, uint64_t id, int write) {
    if (!c) return -1;
    Block *b = find(c, id);
    if (b) {
        c->hits++;
        unlink_block(c, b); push_front(c, b);
        if (write && !b->dirty) { b->dirty = 1; c->dirty_bytes += c->block_size; }
        return 0;
    }
    c->misses++;
    Block *slot = NULL;
    if (c->used < c->cap) slot = &c->blocks[c->used++];
    else {
        slot = c->tail;
        if (slot->dirty) c->dirty_bytes -= c->block_size;
        unlink_block(c, slot);
    }
    slot->id = id; slot->dirty = write ? 1 : 0;
    if (write) c->dirty_bytes += c->block_size;
    push_front(c, slot);
    return 1;
}

uint64_t cache_dirty_bytes(const Cache *c) { return c ? c->dirty_bytes : 0; }

double cache_hit_ratio(const Cache *c) {
    if (!c) return 0.0;
    uint64_t tot = c->hits + c->misses;
    return tot ? (double)c->hits / (double)tot : 0.0;
}

int cache_flush(Cache *c) {
    if (!c) return -1;
    for (uint32_t i = 0; i < c->used; ++i) c->blocks[i].dirty = 0;
    c->dirty_bytes = 0;
    return 0;
}

void cache_free(Cache *c) { if (c) { free(c->blocks); c->blocks = NULL; } }
