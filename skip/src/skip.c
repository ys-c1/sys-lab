#include "skip.h"
#include <stdlib.h>
#include <string.h>

static SNode *node_new(uint64_t k, uint64_t v, int level) {
    SNode *n = (SNode *)calloc(1, sizeof(SNode));
    if (!n) return NULL;
    n->key = k; n->val = v; n->level = level;
    return n;
}

void skip_init(Skip *s) {
    if (!s) return;
    s->head = node_new(0, 0, SKIP_MAX_LEVEL);
    s->level = 1; s->n = 0;
}

void skip_free(Skip *s) {
    if (!s) return;
    SNode *c = s->head;
    while (c) { SNode *nx = c->next[0]; free(c); c = nx; }
    s->head = NULL; s->n = 0;
}

static int node_level(uint64_t k) {
    int lvl = 1;
    uint64_t x = k * 2654435761u;
    while (lvl < SKIP_MAX_LEVEL && (x & 3) == 0) { lvl++; x >>= 2; }
    return lvl;
}

int skip_put(Skip *s, uint64_t k, uint64_t v) {
    if (!s || !s->head) return -1;
    SNode *update[SKIP_MAX_LEVEL];
    SNode *c = s->head;
    for (int i = SKIP_MAX_LEVEL - 1; i >= 0; --i) {
        while (c->next[i] && c->next[i]->key < k) c = c->next[i];
        update[i] = c;
    }
    if (c->next[0] && c->next[0]->key == k) { c->next[0]->val = v; return 0; }
    int lvl = node_level(k);
    if (lvl > s->level) {
        for (int i = s->level; i < lvl; ++i) update[i] = s->head;
        s->level = lvl;
    }
    SNode *n = node_new(k, v, lvl);
    if (!n) return -2;
    for (int i = 0; i < lvl; ++i) { n->next[i] = update[i]->next[i]; update[i]->next[i] = n; }
    s->n++;
    return 0;
}

int skip_get(const Skip *s, uint64_t k, uint64_t *v) {
    if (!s || !s->head) return -1;
    SNode *c = s->head;
    for (int i = s->level - 1; i >= 0; --i)
        while (c->next[i] && c->next[i]->key < k) c = c->next[i];
    c = c->next[0];
    if (c && c->key == k) { if (v) *v = c->val; return 0; }
    return 1;
}

uint64_t skip_count(const Skip *s) { return s ? s->n : 0; }
