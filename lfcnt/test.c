#include "src/lfcnt.h"
#include <pthread.h>
#include <stdio.h>
static LfCnt g;
static void *worker(void *arg) {
    (void)arg;
    for (int i = 0; i < 10000; ++i) lfcnt_add(&g, 1);
    return NULL;
}
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    lfcnt_init(&g);
    pthread_t t[4];
    for (int i = 0; i < 4; ++i) pthread_create(&t[i], NULL, worker, NULL);
    for (int i = 0; i < 4; ++i) pthread_join(t[i], NULL);
    CK(lfcnt_get(&g) == 40000);
    CK(lfcnt_cas_zero(&g, 40000) == 0);
    CK(lfcnt_get(&g) == 0);
    CK(lfcnt_cas_zero(&g, 1) == 1);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
