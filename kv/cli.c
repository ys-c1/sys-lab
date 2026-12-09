#include "src/kv.h"
#include "common.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s wal <ops> <sync01>\n", argv[0]); return 1; }
    const char *wal = argv[1];
    int ops = atoi(argv[2]);
    int sync_now = atoi(argv[3]);
    Kv db;
    if (kv_open(&db, wal, 4096) != 0) return 2;
    char key[32];
    uint64_t t0 = now_ms();
    for (int i = 0; i < ops; ++i) {
        snprintf(key, sizeof key, "k%06d", i);
        if (kv_put(&db, key, (uint64_t)i, sync_now) != 0) return 3;
    }
    uint64_t t1 = now_ms();
    char miss = 0;
    for (int i = 0; i < ops; ++i) {
        snprintf(key, sizeof key, "k%06d", i);
        uint64_t v = 0;
        if (kv_get(&db, key, &v) != 0 || v != (uint64_t)i) { miss = 1; break; }
    }
    printf("{\"ops\":%d,\"sync\":%d,\"ms\":%llu,\"rss_kb\":%ld,\"miss\":%d}\n",
           ops, sync_now, (unsigned long long)(t1 - t0), rss_kb(), (int)miss);
    kv_close(&db);
    return 0;
}
