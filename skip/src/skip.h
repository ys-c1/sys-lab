#ifndef SKIP_H
#define SKIP_H
#include <stdint.h>
#define SKIP_MAX_LEVEL 8
typedef struct SNode {
    uint64_t key, val;
    int level;
    struct SNode *next[SKIP_MAX_LEVEL];
} SNode;
typedef struct { SNode *head; int level; uint64_t n; } Skip;
void skip_init(Skip *s);
void skip_free(Skip *s);
int skip_put(Skip *s, uint64_t k, uint64_t v);
int skip_get(const Skip *s, uint64_t k, uint64_t *v);
uint64_t skip_count(const Skip *s);
#endif
