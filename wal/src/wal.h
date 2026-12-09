#ifndef WAL_H
#define WAL_H
#include <stdint.h>
#include <stdio.h>
typedef struct { FILE *fp; const char *path; uint64_t appended; uint64_t bytes; } Wal;
int wal_open(Wal *w, const char *path);
int wal_append(Wal *w, const void *buf, uint32_t len, int sync_now);
int wal_close(Wal *w);
typedef int (*wal_cb)(const void *buf, uint32_t len, void *ctx);
int wal_recover(const char *path, wal_cb cb, void *ctx, uint64_t *good_cnt, uint64_t *bad_bytes);
#endif
