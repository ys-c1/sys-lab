#include "seglog.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int seglog_open(SegLog *l, const char *dir, uint64_t seg_size) {
    if (!l || !dir || seg_size == 0) return -1;
    if (strlen(dir) >= sizeof(l->dir)) return -2;
    mkdir(dir, 0755);
    strcpy(l->dir, dir);
    l->seg_size = seg_size;
    l->cur = 0;
    l->used = 0;
    l->total_bytes = 0;
    return 0;
}

int seglog_append(SegLog *l, const void *buf, uint32_t len) {
    if (!l || !buf || len == 0) return -1;
    if (len > l->seg_size) return -2;
    if (l->used + len > l->seg_size) { l->cur++; l->used = 0; }
    char path[320];
    snprintf(path, sizeof path, "%s/seg-%05u.log", l->dir, l->cur);
    FILE *f = fopen(path, "ab");
    if (!f) return -3;
    if (fwrite(buf, 1, len, f) != len) { fclose(f); return -4; }
    fclose(f);
    l->used += len;
    l->total_bytes += len;
    return 0;
}

uint64_t seglog_bytes(const SegLog *l) { return l ? l->total_bytes : 0; }
