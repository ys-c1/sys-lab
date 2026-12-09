#include "src/ring.h"
#include "common.h"
#include <pthread.h>
#include <stdio.h>

static Ring g;
static uint64_t N;
static uint64_t g_lost;

static void *producer(void *arg) {
    (void)arg;
    for (uint64_t i = 0; i < N; ++i) while (ring_push(&g, i) != 0) { }
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    uint64_t v, got = 0;
    while (got < N) { if (ring_pop(&g, &v) == 0) ++got; }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s <cap> <count>\n", argv[0]); return 1; }
    uint32_t cap = (uint32_t)atoi(argv[1]);
    N = strtoull(argv[2], NULL, 10);
    if (ring_init(&g, cap) != 0) return 2;
    pthread_t p, c;
    uint64_t t0 = now_ms();
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL); pthread_join(c, NULL);
    uint64_t t1 = now_ms();
    printf("{\"cap\":%u,\"count\":%llu,\"ms\":%llu,\"rss_kb\":%ld,\"lost\":%llu}\n",
           cap, (unsigned long long)N, (unsigned long long)(t1 - t0), rss_kb(),
           (unsigned long long)g_lost);
    ring_free(&g);
    return 0;
}
