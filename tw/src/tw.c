#include "tw.h"
#include <string.h>

static uint32_t slot_of(uint64_t ms) { return (uint32_t)(ms % TW_SLOTS); }

void tw_init(TW *t) { if (t) memset(t, 0, sizeof(*t)); }

int tw_add(TW *t, uint64_t now, uint64_t delay_ms) {
    if (!t || delay_ms == 0) return -1;
    uint32_t s = slot_of(now + delay_ms);
    t->expire_ms[s] = now + delay_ms;
    t->cnt[s]++;
    return 0;
}

uint32_t tw_expire(TW *t, uint64_t now) {
    if (!t) return 0;
    uint32_t done = 0;
    for (uint32_t i = 0; i < TW_SLOTS; ++i) {
        if (t->cnt[i] && t->expire_ms[i] <= now) {
            done += t->cnt[i];
            t->cnt[i] = 0;
            t->expire_ms[i] = 0;
        }
    }
    return done;
}

uint32_t tw_pending(const TW *t) {
    if (!t) return 0;
    uint32_t n = 0;
    for (uint32_t i = 0; i < TW_SLOTS; ++i) n += t->cnt[i];
    return n;
}
