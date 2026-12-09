#include "src/buddy.h"
#include <stdio.h>
#include <stdlib.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)

int main(void) {
    void *pool = malloc(1 << 20);
    Buddy b;
    CK(buddy_init(&b, pool, 1 << 20, 12) == 0);
    CK(b.pages == 256 && buddy_free_bytes(&b) == (1u << 20));
    void *p = buddy_alloc(&b, 0);
    CK(p == pool);
    CK(buddy_free_bytes(&b) == (1u << 20) - 4096);
    CK(buddy_free(&b, p, 0) == 0);
    CK(buddy_free_bytes(&b) == (1u << 20));
    void *q = buddy_alloc(&b, 2);
    CK(q != NULL && buddy_free_bytes(&b) == (1u << 20) - 16384);
    CK(buddy_free(&b, q, 2) == 0);
    CK(buddy_free(&b, (char *)pool + 1, 0) == -3);
    CK(buddy_init(&b, pool, 100, 12) == -2);
    free(pool);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
