#include "src/kv.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)

int main(void) {
    const char *p = "/tmp/kv_test.wal";
    remove(p);
    Kv db;
    CK(kv_open(&db, p, 64) == 0);
    CK(kv_put(&db, "a", 1, 1) == 0);
    CK(kv_put(&db, "b", 2, 0) == 0);
    uint64_t v = 0;
    CK(kv_get(&db, "a", &v) == 0 && v == 1);
    CK(kv_get(&db, "zz", &v) == 1);
    kv_close(&db);

    Kv db2;
    CK(kv_open(&db2, p, 64) == 0);
    CK(kv_recover(&db2) == 0);
    CK(kv_get(&db2, "a", &v) == 0 && v == 1);
    CK(kv_get(&db2, "b", &v) == 0 && v == 2);
    kv_close(&db2);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
