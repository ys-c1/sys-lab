#include "src/buddy.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s <pool_mb> <ops> <free_ratio>\n", argv[0]); return 1; }
    uint64_t mb = (uint64_t)atoi(argv[1]);
    int ops = atoi(argv[2]);
    double fr = atof(argv[3]);
    uint64_t size = mb * 1024 * 1024;
    void *pool = malloc(size);
    if (!pool) return 2;
    Buddy b;
    if (buddy_init(&b, pool, size, 12) != 0) { free(pool); return 3; }
    void *slots[4096] = {0};
    uint64_t t0 = now_ms();
    for (int i = 0; i < ops; ++i) {
        int s = i % 4096;
        if (slots[s]) { buddy_free(&b, slots[s], 0); slots[s] = NULL; }
        if ((double)((i * 2654435761u) % 100) / 100.0 >= fr) slots[s] = buddy_alloc(&b, 0);
    }
    uint64_t t1 = now_ms();
    printf("{\"pool_mb\":%llu,\"ops\":%d,\"free\":%llu,\"frag\":%.4f,\"ms\":%llu,\"rss_kb\":%ld}\n",
           (unsigned long long)mb, ops, (unsigned long long)buddy_free_bytes(&b),
           buddy_fragmentation(&b), (unsigned long long)(t1 - t0), rss_kb());
    free(pool);
    return 0;
}
