#include "src/cache.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)

int main(void) {
    Cache c;
    CK(cache_init(&c, 2, 4096) == 0);
    CK(cache_access(&c, 1, 0) == 1);
    CK(cache_access(&c, 1, 0) == 0);
    CK(cache_access(&c, 2, 1) == 1);
    CK(cache_dirty_bytes(&c) == 4096);
    CK(cache_access(&c, 3, 0) == 1);
    CK(cache_hit_ratio(&c) > 0.2 && cache_hit_ratio(&c) < 0.4);
    CK(cache_flush(&c) == 0 && cache_dirty_bytes(&c) == 0);
    cache_free(&c);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
