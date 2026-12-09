#include "src/hashidx.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    HashIdx h;
    CK(hidx_init(&h, 64) == 0);
    CK(hidx_put(&h, 1, 10) == 0);
    CK(hidx_put(&h, 2, 20) == 0);
    uint64_t v = 0;
    CK(hidx_get(&h, 1, &v) == 0 && v == 10);
    CK(hidx_del(&h, 1) == 0);
    CK(hidx_get(&h, 1, &v) == 1);
    CK(hidx_get(&h, 2, &v) == 0 && v == 20);
    CK(hidx_put(&h, 1, 11) == 0);
    CK(hidx_get(&h, 1, &v) == 0 && v == 11);
    hidx_free(&h);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
