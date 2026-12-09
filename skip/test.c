#include "src/skip.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    Skip s;
    skip_init(&s);
    for (uint64_t i = 1; i <= 100; ++i) CK(skip_put(&s, i * 2, i) == 0);
    uint64_t v = 0;
    CK(skip_get(&s, 20, &v) == 0 && v == 10);
    CK(skip_get(&s, 21, &v) == 1);
    CK(skip_count(&s) == 100);
    CK(skip_put(&s, 20, 99) == 0);
    CK(skip_get(&s, 20, &v) == 0 && v == 99);
    skip_free(&s);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
