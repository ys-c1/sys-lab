#ifndef SEGLOG_H
#define SEGLOG_H
#include <stdint.h>
typedef struct {
    char dir[256];
    uint64_t seg_size;
    uint32_t cur;
    uint64_t used;
    uint64_t total_bytes;
} SegLog;
int seglog_open(SegLog *l, const char *dir, uint64_t seg_size);
int seglog_append(SegLog *l, const void *buf, uint32_t len);
uint64_t seglog_bytes(const SegLog *l);
#endif
