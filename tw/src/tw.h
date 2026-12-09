#ifndef TW_H
#define TW_H
#include <stdint.h>
#define TW_SLOTS 64
typedef struct { uint64_t expire_ms[TW_SLOTS]; uint32_t cnt[TW_SLOTS]; } TW;
void tw_init(TW *t);
int tw_add(TW *t, uint64_t now, uint64_t delay_ms);
uint32_t tw_expire(TW *t, uint64_t now);
uint32_t tw_pending(const TW *t);
#endif
