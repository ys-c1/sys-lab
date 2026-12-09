#include "lfcnt.h"

void lfcnt_init(LfCnt *c) { if (c) __atomic_store_n(&c->v, 0, __ATOMIC_RELAXED); }

uint64_t lfcnt_add(LfCnt *c, uint64_t d) {
    if (!c) return 0;
    return __atomic_fetch_add(&c->v, d, __ATOMIC_ACQ_REL);
}

uint64_t lfcnt_get(const LfCnt *c) { return c ? __atomic_load_n(&c->v, __ATOMIC_ACQUIRE) : 0; }

int lfcnt_cas_zero(LfCnt *c, uint64_t expect) {
    if (!c) return -1;
    uint64_t e = expect;
    return __atomic_compare_exchange_n(&c->v, &e, 0, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE) ? 0 : 1;
}
