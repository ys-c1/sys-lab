#include "src/cache.h"
#include "common.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s <cap_blocks> <ops> [hot_ratio]\n", argv[0]); return 1; }
    uint32_t cap = (uint32_t)atoi(argv[1]);
    int ops = atoi(argv[2]);
    double hot = argc > 3 ? atof(argv[3]) : 0.8;
    Cache c;
    if (cache_init(&c, cap, 4096) != 0) return 2;
    uint64_t t0 = now_ms();
    for (int i = 0; i < ops; ++i) {
        double r = (double)((i * 1103515245u + 12345u) & 0xFFFFFF) / (double)0xFFFFFF;
        uint64_t id = (r < hot) ? (uint64_t)(i % 64) : (uint64_t)(i * 7 % 100000);
        cache_access(&c, id, i % 5 == 0);
    }
    uint64_t t1 = now_ms();
    printf("{\"cap\":%u,\"ops\":%d,\"hit\":%.4f,\"dirty\":%llu,\"ms\":%llu,\"rss_kb\":%ld}\n",
           cap, ops, cache_hit_ratio(&c), (unsigned long long)cache_dirty_bytes(&c),
           (unsigned long long)(t1 - t0), rss_kb());
    cache_free(&c);
    return 0;
}
