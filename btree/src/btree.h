#ifndef BTREE_H
#define BTREE_H
#include <stdint.h>
typedef struct {
    uint64_t *keys;
    uint64_t *vals;
    uint64_t cap;
    uint64_t n;
} BTree;
void bt_init(BTree *t);
void bt_free(BTree *t);
int bt_put(BTree *t, uint64_t k, uint64_t v);
int bt_get(const BTree *t, uint64_t k, uint64_t *v);
uint64_t bt_scan(const BTree *t, uint64_t lo, uint64_t hi, uint64_t *sum);
uint64_t bt_size(const BTree *t);
#endif
