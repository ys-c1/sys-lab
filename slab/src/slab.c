#include "slab.h"
#include <string.h>

int slab_init(Slab *s, void *mem, uint32_t obj_size, uint32_t cap) {
    if (!s || !mem || obj_size < sizeof(void *) || cap == 0) return -1;
    memset(s, 0, sizeof(*s));
    s->mem = (unsigned char *)mem;
    s->obj_size = obj_size;
    s->cap = cap;
    for (uint32_t i = 0; i < cap; ++i) {
        void **slot = (void **)(s->mem + (size_t)i * obj_size);
        *slot = s->free_list;
        s->free_list = slot;
    }
    return 0;
}

void *slab_alloc(Slab *s) {
    if (!s || !s->free_list) return NULL;
    void *p = s->free_list;
    s->free_list = *(void **)p;
    s->used++;
    return p;
}

int slab_free(Slab *s, void *p) {
    if (!s || !p) return -1;
    unsigned char *q = (unsigned char *)p;
    if (q < s->mem || q >= s->mem + (size_t)s->obj_size * s->cap) return -2;
    if ((size_t)(q - s->mem) % s->obj_size != 0) return -3;
    *(void **)p = s->free_list;
    s->free_list = p;
    s->used--;
    return 0;
}

uint32_t slab_used(const Slab *s) { return s ? s->used : 0; }
