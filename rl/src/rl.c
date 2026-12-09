#include "rl.h"

void rl_init(RL *r, uint64_t cap, uint64_t refill_ms, uint64_t now) {
    if (!r) return;
    r->cap = cap; r->tokens = cap; r->refill_ms = refill_ms; r->last_ms = now;
}

static void refill(RL *r, uint64_t now) {
    if (r->refill_ms == 0 || now <= r->last_ms) return;
    uint64_t add = (now - r->last_ms) / r->refill_ms;
    if (add) {
        r->tokens = (r->tokens + add > r->cap) ? r->cap : r->tokens + add;
        r->last_ms += add * r->refill_ms;
    }
}

int rl_take(RL *r, uint64_t n, uint64_t now) {
    if (!r) return -1;
    refill(r, now);
    if (r->tokens < n) return 1;
    r->tokens -= n;
    return 0;
}

uint64_t rl_tokens(const RL *r) { return r ? r->tokens : 0; }
