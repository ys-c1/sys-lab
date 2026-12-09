#include "src/bloom.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    Bloom b;
    CK(bloom_init(&b, 1024, 3) == 0);
    CK(bloom_add(&b, "abc") == 0);
    CK(bloom_maybe(&b, "abc") == 1);
    CK(bloom_maybe(&b, "abd") == 0);
    CK(bloom_init(&b, 0, 3) == -1);
    bloom_free(&b);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
