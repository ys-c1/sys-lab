#include "src/opool.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    OPool p;
    CK(opool_init(&p, 4) == 0);
    uint32_t idx = 0; uint64_t gen = 0;
    CK(opool_acquire(&p, &idx, &gen) == 0);
    CK(opool_acquire(&p, &idx, &gen) == 0);
    CK(p.used == 2);
    CK(opool_release(&p, 0, 1) == 0);
    CK(opool_release(&p, 0, 1) == -2);
    CK(opool_release(&p, 0, 99) == -2);
    uint32_t i2; uint64_t g2;
    CK(opool_acquire(&p, &i2, &g2) == 0);
    CK(opool_release(&p, i2, g2 + 7) == -3);
    opool_free(&p);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
