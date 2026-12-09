#include "src/seglog.h"
#include <stdio.h>
#include <string.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    SegLog l;
    CK(seglog_open(&l, "/tmp/seglog_t", 16) == 0);
    CK(seglog_append(&l, "aaaaaaaa", 8) == 0);
    CK(seglog_append(&l, "bbbbbbbbbbbb", 12) == 0);
    CK(l.cur == 1);
    CK(seglog_bytes(&l) == 20);
    CK(seglog_append(&l, "x", 20) == -2);
    CK(seglog_open(&l, "/tmp/seglog_t", 0) == -1);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
