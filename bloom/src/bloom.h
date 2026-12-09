#ifndef BLOOM_H
#define BLOOM_H
#include <stdint.h>
typedef struct { unsigned char *bits; uint64_t nbits; uint32_t hashes; } Bloom;
int bloom_init(Bloom *b, uint64_t nbits, uint32_t hashes);
void bloom_free(Bloom *b);
int bloom_add(Bloom *b, const char *key);
int bloom_maybe(const Bloom *b, const char *key);
#endif
