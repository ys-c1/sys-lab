#ifndef PAGER_H
#define PAGER_H
#include <stdint.h>
typedef struct { int fd; uint64_t page_size; uint64_t npages; unsigned char *buf; } Pager;
int pager_open(Pager *p, const char *path, uint64_t page_size, uint64_t npages);
int pager_write(Pager *p, uint64_t idx, const void *buf, uint64_t len);
int pager_read(Pager *p, uint64_t idx, void *buf, uint64_t len);
int pager_sync(Pager *p);
void pager_close(Pager *p);
#endif
