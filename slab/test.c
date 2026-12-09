#include "src/slab.h"
#include <stdio.h>
#include <stdlib.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    void *mem = calloc(64, 32);
    Slab s;
    CK(slab_init(&s, mem, 32, 64) == 0);
    void *a = slab_alloc(&s);
    void *b = slab_alloc(&s);
    CK(a && b && a != b);
    CK(slab_used(&s) == 2);
    CK(slab_free(&s, a) == 0);
    CK(slab_used(&s) == 1);
    CK(slab_free(&s, (char *)mem + 1) == -3);
    CK(slab_init(&s, mem, 4, 64) == -1);
    free(mem);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
