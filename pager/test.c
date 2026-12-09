#include "src/pager.h"
#include <stdio.h>
#include <string.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    Pager p;
    remove("/tmp/pager_t.bin");
    CK(pager_open(&p, "/tmp/pager_t.bin", 512, 8) == 0);
    CK(pager_write(&p, 0, "hello", 5) == 0);
    char buf[8] = {0};
    CK(pager_read(&p, 0, buf, 5) == 0 && memcmp(buf, "hello", 5) == 0);
    CK(pager_write(&p, 8, "x", 1) == -1);
    CK(pager_sync(&p) == 0);
    pager_close(&p);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
