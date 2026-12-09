#include "src/dblbuf.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    unsigned char a[8], b[8];
    DblBuf d;
    CK(db_init(&d, a, b, 8) == 0);
    CK(db_write(&d, (const unsigned char *)"abc", 3) == 0);
    CK(db_pending(&d) == 3);
    CK(db_swap(&d) == 0);
    CK(db_write(&d, (const unsigned char *)"xy", 2) == 0);
    CK(db_pending(&d) == 2);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
