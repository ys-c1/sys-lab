#include "src/ring.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)

int main(void) {
    Ring r;
    CK(ring_init(&r, 4) == 0);
    CK(ring_pop(&r, NULL) == 1);
    for (uint64_t i = 0; i < 4; ++i) CK(ring_push(&r, i) == 0);
    CK(ring_push(&r, 99) == 1);
    uint64_t v = 0;
    CK(ring_pop(&r, &v) == 0 && v == 0);
    CK(ring_push(&r, 4) == 0);
    ring_free(&r);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
