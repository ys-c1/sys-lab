#include "src/tw.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    TW t;
    tw_init(&t);
    CK(tw_add(&t, 0, 10) == 0);
    CK(tw_add(&t, 0, 20) == 0);
    CK(tw_pending(&t) == 2);
    CK(tw_expire(&t, 5) == 0);
    CK(tw_expire(&t, 10) == 1);
    CK(tw_expire(&t, 25) == 1);
    CK(tw_pending(&t) == 0);
    CK(tw_add(&t, 0, 0) == -1);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
