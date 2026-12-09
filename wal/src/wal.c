#include "wal.h"
#include "common.h"

int wal_open(Wal *w, const char *path) {
    if (!w || !path) return -1;
    w->fp = fopen(path, "ab");
    if (!w->fp) return -2;
    w->path = path; w->appended = 0; w->bytes = 0;
    return 0;
}

int wal_append(Wal *w, const void *buf, uint32_t len, int sync_now) {
    if (!w || !buf || len == 0) return -1;
    uint32_t crc = crc32_bytes(buf, len);
    if (fwrite(&len, 4, 1, w->fp) != 1) return -2;
    if (fwrite(&crc, 4, 1, w->fp) != 1) return -2;
    if (fwrite(buf, 1, len, w->fp) != len) return -2;
    w->appended++; w->bytes += 8 + len;
    if (sync_now && fflush(w->fp) != 0) return -3;
    if (sync_now && fsync(fileno(w->fp)) != 0) return -4;
    return 0;
}

int wal_close(Wal *w) {
    if (!w || !w->fp) return -1;
    if (fflush(w->fp) != 0) { fclose(w->fp); return -2; }
    fsync(fileno(w->fp));
    fclose(w->fp); w->fp = NULL;
    return 0;
}

int wal_recover(const char *path, wal_cb cb, void *ctx, uint64_t *good_cnt, uint64_t *bad_bytes) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    uint64_t good = 0, bad = 0;
    unsigned char *buf = NULL;
    for (;;) {
        uint32_t len = 0, crc = 0;
        size_t n1 = fread(&len, 1, 4, f);
        if (n1 < 4) { bad += n1; break; }
        size_t n2 = fread(&crc, 1, 4, f);
        if (n2 < 4) { bad += 4 + n2; break; }
        if (len == 0 || len > (1u << 20)) { bad += 8; break; }
        buf = (unsigned char *)realloc(buf, len);
        if (!buf) { fclose(f); return -2; }
        size_t got = fread(buf, 1, len, f);
        if (got != len) { bad += 8 + got; break; }
        if (crc32_bytes(buf, len) != crc) { bad += 8 + len; break; }
        if (cb && cb(buf, len, ctx) != 0) { bad += 8 + len; break; }
        good++;
    }
    free(buf);
    fclose(f);
    if (good_cnt) *good_cnt = good;
    if (bad_bytes) *bad_bytes = bad;
    return 0;
}
