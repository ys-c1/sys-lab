#include "btree.h"
#include <stdlib.h>
#include <string.h>

#define BT_INIT_CAP 64

void bt_init(BTree *t) {
    if (!t) return;
    t->keys = NULL; t->vals = NULL; t->cap = 0; t->n = 0;
}

void bt_free(BTree *t) {
    if (!t) return;
    free(t->keys); free(t->vals);
    t->keys = t->vals = NULL; t->cap = t->n = 0;
}

static int grow(BTree *t) {
    uint64_t cap = t->cap ? t->cap * 2 : BT_INIT_CAP;
    uint64_t *k = (uint64_t *)realloc(t->keys, cap * sizeof(uint64_t));
    if (!k) return -1;
    t->keys = k;
    uint64_t *v = (uint64_t *)realloc(t->vals, cap * sizeof(uint64_t));
    if (!v) return -1;
    t->vals = v;
    t->cap = cap;
    return 0;
}

static uint64_t lower_bound(const BTree *t, uint64_t k) {
    uint64_t lo = 0, hi = t->n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (t->keys[mid] < k) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int bt_put(BTree *t, uint64_t k, uint64_t v) {
    if (!t) return -1;
    if (t->n == t->cap && grow(t) != 0) return -2;
    uint64_t at = lower_bound(t, k);
    if (at < t->n && t->keys[at] == k) { t->vals[at] = v; return 0; }
    if (at < t->n) {
        memmove(&t->keys[at + 1], &t->keys[at], (t->n - at) * sizeof(uint64_t));
        memmove(&t->vals[at + 1], &t->vals[at], (t->n - at) * sizeof(uint64_t));
    }
    t->keys[at] = k; t->vals[at] = v; t->n++;
    return 0;
}

int bt_get(const BTree *t, uint64_t k, uint64_t *v) {
    if (!t || t->n == 0) return 1;
    uint64_t at = lower_bound(t, k);
    if (at < t->n && t->keys[at] == k) { if (v) *v = t->vals[at]; return 0; }
    return 1;
}

uint64_t bt_scan(const BTree *t, uint64_t lo, uint64_t hi, uint64_t *sum) {
    uint64_t acc = 0;
    if (t) {
        for (uint64_t i = lower_bound(t, lo); i < t->n && t->keys[i] <= hi; ++i) acc += t->vals[i];
    }
    if (sum) *sum = acc;
    return acc;
}

uint64_t bt_size(const BTree *t) { return t ? t->n : 0; }
