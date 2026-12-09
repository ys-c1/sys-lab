#include "src/btree.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s <n> <queries> <scan_span>\n", argv[0]); return 1; }
    int n = atoi(argv[1]), q = atoi(argv[2]);
    uint64_t span = strtoull(argv[3], NULL, 10);
    BTree t;
    bt_init(&t);
    uint64_t t0 = now_ms();
    for (int i = 0; i < n; ++i) {
        uint64_t k = (uint64_t)((i * 2654435761u) % (unsigned)n * 2 + 1);
        if (bt_put(&t, k, i) != 0) return 2;
    }
    uint64_t t1 = now_ms();
    int miss = 0;
    for (int i = 0; i < q; ++i) {
        uint64_t v = 0;
        if (bt_get(&t, (uint64_t)(i % n), &v) == 0) { } else ++miss;
    }
    uint64_t sum = 0;
    bt_scan(&t, 0, span, &sum);
    uint64_t t2 = now_ms();
    printf("{\"n\":%d,\"ins_ms\":%llu,\"q\":%d,\"q_ms\":%llu,\"miss\":%d,\"sum\":%llu,\"rss_kb\":%ld}\n",
           n, (unsigned long long)(t1 - t0), q, (unsigned long long)(t2 - t1),
           miss, (unsigned long long)sum, rss_kb());
    bt_free(&t);
    return 0;
}
