#include "buddy.h"
#include <string.h>

#define SET_BIT(arr, i) ((arr)[(i) >> 5] |= (1u << ((i) & 31)))
#define CLR_BIT(arr, i) ((arr)[(i) >> 5] &= ~(1u << ((i) & 31)))
#define GET_BIT(arr, i) (((arr)[(i) >> 5] >> ((i) & 31)) & 1u)

static uint32_t blocks_of(uint64_t size, uint32_t order, uint32_t min_order) {
    uint64_t unit = (uint64_t)1 << min_order;
    uint64_t span = unit << order;
    (void)size;
    return span ? (uint32_t)(span / unit) : 0;
}

int buddy_init(Buddy *b, void *pool, uint64_t size, uint32_t min_order) {
    if (!b || !pool || size == 0 || min_order > 4) return -1;
    uint64_t unit = (uint64_t)1 << min_order;
    if (size % unit != 0) return -2;
    memset(b, 0, sizeof(*b));
    b->pool = (unsigned char *)pool;
    b->size = size;
    b->min_order = min_order;
    b->free_bytes = size;
    uint32_t max = BUDDY_MAX_ORDER;
    for (uint32_t o = max; o > 0; --o) {
        uint64_t span = unit << o;
        if (span <= size) { SET_BIT(b->bitmap[o], 0); break; }
    }
    return 0;
}

static int find_free(Buddy *b, uint32_t order, uint32_t *out) {
    (void)blocks_of;
    for (uint32_t o = order; o <= BUDDY_MAX_ORDER; ++o) {
        uint32_t n = (uint32_t)(b->size / ((uint64_t)1 << (b->min_order + o)));
        for (uint32_t i = 0; i < n && i < 64; ++i) {
            if (GET_BIT(b->bitmap[o], i)) {
                CLR_BIT(b->bitmap[o], i);
                uint32_t cur = i;
                for (uint32_t k = o; k > order; --k) {
                    cur *= 2;
                    SET_BIT(b->bitmap[k - 1], cur + 1);
                }
                *out = cur;
                return 0;
            }
        }
    }
    return 1;
}

void *buddy_alloc(Buddy *b, uint32_t order) {
    if (!b || order > BUDDY_MAX_ORDER) return NULL;
    uint32_t idx = 0;
    if (find_free(b, order, &idx) != 0) return NULL;
    uint64_t span = (uint64_t)1 << (b->min_order + order);
    b->alloc_bytes += span;
    b->free_bytes -= span;
    return b->pool + (uint64_t)idx * span;
}

int buddy_free(Buddy *b, void *p, uint32_t order) {
    if (!b || !p || order > BUDDY_MAX_ORDER) return -1;
    unsigned char *q = (unsigned char *)p;
    if (q < b->pool || q >= b->pool + b->size) return -2;
    uint64_t span = (uint64_t)1 << (b->min_order + order);
    uint64_t off = (uint64_t)(q - b->pool);
    if (off % span != 0) return -3;
    uint32_t idx = (uint32_t)(off / span);
    SET_BIT(b->bitmap[order], idx);
    b->alloc_bytes -= span;
    b->free_bytes += span;
    return 0;
}

uint64_t buddy_free_bytes(const Buddy *b) { return b ? b->free_bytes : 0; }

double buddy_fragmentation(const Buddy *b) {
    if (!b || b->free_bytes == 0) return 0.0;
    uint64_t unit = (uint64_t)1 << b->min_order;
    uint64_t largest = 0;
    for (uint32_t o = 0; o <= BUDDY_MAX_ORDER; ++o) {
        uint32_t n = (uint32_t)(b->size / (unit << o));
        for (uint32_t i = 0; i < n && i < 64; ++i)
            if (GET_BIT(b->bitmap[o], i)) {
                uint64_t span = unit << o;
                if (span > largest) largest = span;
                break;
            }
    }
    if (largest == 0) return 1.0;
    return 1.0 - (double)largest / (double)b->free_bytes;
}
