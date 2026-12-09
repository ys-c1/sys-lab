#ifndef LFCNT_H
#define LFCNT_H
#include <stdint.h>
typedef struct { uint64_t v; } LfCnt;
void lfcnt_init(LfCnt *c);
uint64_t lfcnt_add(LfCnt *c, uint64_t d);
uint64_t lfcnt_get(const LfCnt *c);
int lfcnt_cas_zero(LfCnt *c, uint64_t expect);
#endif
