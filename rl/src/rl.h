#ifndef RL_H
#define RL_H
#include <stdint.h>
typedef struct { uint64_t cap; uint64_t tokens; uint64_t refill_ms; uint64_t last_ms; } RL;
void rl_init(RL *r, uint64_t cap, uint64_t refill_ms, uint64_t now);
int rl_take(RL *r, uint64_t n, uint64_t now);
uint64_t rl_tokens(const RL *r);
#endif
