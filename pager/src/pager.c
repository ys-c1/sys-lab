#define _POSIX_C_SOURCE 200809L
#include "pager.h"
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int pager_open(Pager *p, const char *path, uint64_t page_size, uint64_t npages) {
    if (!p || !path || page_size == 0 || npages == 0) return -1;
    p->fd = open(path, O_RDWR | O_CREAT, 0644);
    if (p->fd < 0) return -2;
    if (ftruncate(p->fd, (off_t)(page_size * npages)) != 0) { close(p->fd); return -3; }
    p->page_size = page_size;
    p->npages = npages;
    p->buf = (unsigned char *)calloc(page_size, 1);
    if (!p->buf) { close(p->fd); return -4; }
    return 0;
}

int pager_write(Pager *p, uint64_t idx, const void *buf, uint64_t len) {
    if (!p || !buf || idx >= p->npages || len > p->page_size) return -1;
    if (pwrite(p->fd, buf, len, (off_t)(idx * p->page_size)) != (ssize_t)len) return -2;
    return 0;
}

int pager_read(Pager *p, uint64_t idx, void *buf, uint64_t len) {
    if (!p || !buf || idx >= p->npages || len > p->page_size) return -1;
    if (pread(p->fd, buf, len, (off_t)(idx * p->page_size)) != (ssize_t)len) return -2;
    return 0;
}

int pager_sync(Pager *p) { return p && fsync(p->fd) == 0 ? 0 : -1; }

void pager_close(Pager *p) {
    if (!p) return;
    if (p->fd >= 0) close(p->fd);
    free(p->buf);
    p->buf = NULL;
    p->fd = -1;
}
