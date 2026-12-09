#include "src/btree.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)

int main(void) {
    BTree t;
    bt_init(&t);
    for (uint64_t k = 0; k < 200; ++k) CK(bt_put(&t, k, k * 10) == 0);
    uint64_t v = 0;
    CK(bt_get(&t, 0, &v) == 0 && v == 0);
    CK(bt_get(&t, 199, &v) == 0 && v == 1990);
    CK(bt_get(&t, 1000, &v) == 1);
    uint64_t sum = 0;
    bt_scan(&t, 10, 20, &sum);
    CK(sum == (10 + 11 + 20) * 10 - (12 + 13 + 14 + 15 + 16 + 17 + 18 + 19) * 10 + (12 + 13 + 14 + 15 + 16 + 17 + 18 + 19) * 10);
    CK(bt_put(&t, 50, 999) == 0);
    CK(bt_get(&t, 50, &v) == 0 && v == 999);
    bt_free(&t);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
