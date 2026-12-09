#ifndef SLAB_H
#define SLAB_H
#include <stdint.h>
typedef struct { unsigned char *mem; uint32_t obj_size; uint32_t cap; uint32_t used; void *free_list; } Slab;
int slab_init(Slab *s, void *mem, uint32_t obj_size, uint32_t cap);
void *slab_alloc(Slab *s);
int slab_free(Slab *s, void *p);
uint32_t slab_used(const Slab *s);
#endif
