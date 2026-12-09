#include "btree.h"
#include <stdlib.h>
#include <string.h>

static BNode *node_new(int leaf) {
    BNode *n = (BNode *)calloc(1, sizeof(BNode));
    if (n) { n->leaf = leaf; n->next = NULL; }
    return n;
}

void bt_init(BTree *t) { if (t) { t->root = node_new(1); t->count = 0; } }

static void free_node(BNode *n) {
    if (!n) return;
    if (!n->leaf) for (int i = 0; i <= n->n; ++i) free_node(n->kids[i]);
    free(n);
}

void bt_free(BTree *t) { if (t) { free_node(t->root); t->root = NULL; t->count = 0; } }

static int leaf_pos(BNode *n, uint64_t k) {
    int i = 0;
    while (i < n->n && n->keys[i] < k) ++i;
    return i;
}

static int split_child(BNode *parent, int idx, BNode *child) {
    BNode *right = node_new(child->leaf);
    if (!right) return -1;
    int mid = BT_ORDER / 2;
    right->n = child->n - mid - 1;
    for (int i = 0; i < right->n; ++i) {
        right->keys[i] = child->keys[mid + 1 + i];
        right->vals[i] = child->vals[mid + 1 + i];
    }
    if (!child->leaf)
        for (int i = 0; i <= right->n; ++i) right->kids[i] = child->kids[mid + 1 + i];
    right->next = child->next;
    child->next = right;
    child->n = mid;
    for (int i = parent->n; i > idx; --i) {
        parent->keys[i] = parent->keys[i - 1];
        parent->vals[i] = parent->vals[i - 1];
        parent->kids[i + 1] = parent->kids[i];
    }
    parent->keys[idx] = child->keys[mid];
    parent->vals[idx] = child->vals[mid];
    parent->kids[idx + 1] = right;
    parent->n++;
    return 0;
}

int bt_put(BTree *t, uint64_t k, uint64_t v) {
    if (!t || !t->root) return -1;
    if (t->root->n == BT_ORDER) {
        BNode *n = node_new(0);
        if (!n) return -2;
        n->kids[0] = t->root;
        if (split_child(n, 0, t->root) != 0) { free(n); return -3; }
        t->root = n;
    }
    BNode *cur = t->root;
    while (!cur->leaf) {
        int i = 0;
        while (i < cur->n && cur->keys[i] < k) ++i;
        if (cur->kids[i]->n == BT_ORDER && split_child(cur, i, cur->kids[i]) != 0) return -4;
        while (i < cur->n && cur->keys[i] < k) ++i;
        cur = cur->kids[i];
    }
    int i = leaf_pos(cur, k);
    if (i < cur->n && cur->keys[i] == k) { cur->vals[i] = v; return 0; }
    for (int j = cur->n; j > i; --j) { cur->keys[j] = cur->keys[j-1]; cur->vals[j] = cur->vals[j-1]; }
    cur->keys[i] = k; cur->vals[i] = v; cur->n++;
    t->count++;
    return 0;
}

int bt_get(const BTree *t, uint64_t k, uint64_t *v) {
    if (!t || !t->root) return -1;
    BNode *cur = t->root;
    while (!cur->leaf) {
        int i = 0;
        while (i < cur->n && cur->keys[i] < k) ++i;
        cur = cur->kids[i];
    }
    int i = leaf_pos(cur, k);
    if (i < cur->n && cur->keys[i] == k) { if (v) *v = cur->vals[i]; return 0; }
    return 1;
}

uint64_t bt_scan(const BTree *t, uint64_t lo, uint64_t hi, uint64_t *sum) {
    if (!t || !t->root) return 0;
    BNode *cur = t->root;
    while (!cur->leaf) {
        int i = 0;
        while (i < cur->n && cur->keys[i] < lo) ++i;
        cur = cur->kids[i];
    }
    uint64_t acc = 0;
    while (cur) {
        for (int i = 0; i < cur->n; ++i)
            if (cur->keys[i] >= lo && cur->keys[i] <= hi) acc += cur->vals[i];
        if (cur->n && cur->keys[cur->n - 1] > hi) break;
        cur = cur->next;
    }
    if (sum) *sum = acc;
    return acc;
}
