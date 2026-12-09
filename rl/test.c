#include "src/rl.h"
#include <stdio.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    RL r;
    rl_init(&r, 10, 100, 0);
    CK(rl_take(&r, 4, 0) == 0);
    CK(rl_tokens(&r) == 6);
    CK(rl_take(&r, 7, 0) == 1);
    CK(rl_take(&r, 6, 100) == 0);
    CK(rl_take(&r, 1, 100) == 0);
    CK(rl_take(&r, 1, 100) == 1);
    CK(rl_take(&r, 1, 200) == 0);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
