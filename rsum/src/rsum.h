#ifndef RSUM_H
#define RSUM_H
#include <stdint.h>
typedef struct { uint32_t sum; uint32_t base; } RSum;
void rsum_init(RSum *r);
void rsum_reset(RSum *r, const unsigned char *data, uint32_t len);
void rsum_roll(RSum *r, unsigned char out, unsigned char in, uint32_t len);
uint32_t rsum_value(const RSum *r);
#endif
