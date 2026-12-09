#define _POSIX_C_SOURCE 200809L
#include "segread.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int segr_open(SegReader *r, const char *path) {
    if (!r || !path) return -1;
    struct stat st;
    r->fd = open(path, O_RDONLY);
    if (r->fd < 0) return -2;
    if (fstat(r->fd, &st) != 0) { close(r->fd); return -3; }
    r->size = (uint64_t)st.st_size;
    r->pos = 0;
    return 0;
}

int segr_read(SegReader *r, void *buf, uint32_t len) {
    if (!r || !buf || r->fd < 0) return -1;
    if (r->pos + len > r->size) return -2;
    ssize_t n = pread(r->fd, buf, len, (off_t)r->pos);
    if (n != (ssize_t)len) return -3;
    r->pos += len;
    return 0;
}

int segr_seek(SegReader *r, uint64_t pos) {
    if (!r || pos > r->size) return -1;
    r->pos = pos;
    return 0;
}

void segr_close(SegReader *r) {
    if (!r) return;
    if (r->fd >= 0) close(r->fd);
    r->fd = -1;
    r->size = 0;
    r->pos = 0;
}
