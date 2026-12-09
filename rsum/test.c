#include "src/rsum.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    RSum r;
    unsigned char a[4] = {1, 2, 3, 4};
    rsum_init(&r);
    rsum_reset(&r, a, 4);
    CK(rsum_value(&r) == 10);
    rsum_roll(&r, 1, 10, 4);
    CK(rsum_value(&r) == 19);
    rsum_roll(&r, 10, 1, 4);
    CK(rsum_value(&r) == 10);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
