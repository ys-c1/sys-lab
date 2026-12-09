#include "src/batchw.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    char buf[16];
    BatchW b;
    CK(bw_init(&b, buf, 16) == 0);
    CK(bw_add(&b, "abcdefgh", 8) == 0);
    CK(bw_add(&b, "1234567890", 10) == 0);
    CK(b.flushed == 1);
    CK(bw_bytes(&b) == 8);
    CK(bw_add(&b, "0123456789012345", 16) == 0);
    CK(bw_add(&b, "01234567890123456", 17) == -3);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
