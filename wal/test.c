#include "src/wal.h"
#include "common.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
static int cnt = 0;
static int cb(const void *b, uint32_t n, void *ctx) { (void)b; (void)n; (void)ctx; cnt++; return 0; }

int main(void) {
    const char *p = "/tmp/wal_test.bin";
    remove(p);
    Wal w;
    CK(wal_open(&w, p) == 0);
    CK(wal_append(&w, "abc", 3, 1) == 0);
    CK(wal_append(&w, "de", 2, 0) == 0);
    CK(wal_close(&w) == 0);
    uint64_t good = 0, bad = 0;
    CK(wal_recover(p, cb, NULL, &good, &bad) == 0);
    CK(good == 2 && bad == 0 && cnt == 2);
    FILE *f = fopen(p, "ab");
    fwrite("\x09\x00\x00", 1, 3, f);
    fclose(f);
    good = 0; bad = 0;
    CK(wal_recover(p, cb, NULL, &good, &bad) == 0);
    CK(good == 2 && bad > 0);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
