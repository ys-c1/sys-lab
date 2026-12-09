#ifndef BTREE_H
#define BTREE_H
#include <stdint.h>
#define BT_ORDER 4
typedef struct BNode {
    int leaf;
    int n;
    uint64_t keys[BT_ORDER];
    uint64_t vals[BT_ORDER];
    struct BNode *kids[BT_ORDER + 1];
    struct BNode *next;
} BNode;
typedef struct { BNode *root; uint64_t count; } BTree;
void bt_init(BTree *t);
void bt_free(BTree *t);
int bt_put(BTree *t, uint64_t k, uint64_t v);
int bt_get(const BTree *t, uint64_t k, uint64_t *v);
uint64_t bt_scan(const BTree *t, uint64_t lo, uint64_t hi, uint64_t *sum);
#endif
