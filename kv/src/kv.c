#include "kv.h"
#include "common.h"
#include "../../wal/src/wal.h"

static uint32_t hash(const char *s) {
    uint32_t h = 2166136261u;
    while (*s) { h ^= (unsigned char)*s++; h *= 16777619u; }
    return h;
}

int kv_open(Kv *db, const char *wal_path, uint32_t cap) {
    if (!db || !wal_path || cap < 8) return -1;
    db->slots = (KvSlot *)calloc(cap, sizeof(KvSlot));
    if (!db->slots) return -2;
    db->cap = cap; db->used = 0;
    db->wal_path = (char *)malloc(strlen(wal_path) + 1);
    if (!db->wal_path) { free(db->slots); return -3; }
    memcpy(db->wal_path, wal_path, strlen(wal_path) + 1);
    return 0;
}

static int put_raw(Kv *db, const char *key, uint64_t val) {
    uint32_t i = hash(key) & (db->cap - 1);
    for (uint32_t n = 0; n < db->cap; ++n) {
        KvSlot *s = &db->slots[(i + n) & (db->cap - 1)];
        if (!s->used) {
            s->used = 1;
            s->key = (char *)malloc(strlen(key) + 1);
            if (!s->key) return -5;
            memcpy(s->key, key, strlen(key) + 1);
            s->val = val; db->used++;
            return 0;
        }
        if (strcmp(s->key, key) == 0) { s->val = val; return 0; }
    }
    return -3;
}

int kv_put(Kv *db, const char *key, uint64_t val, int sync_now) {
    if (!db || !key) return -1;
    char buf[256];
    int n = snprintf(buf, sizeof buf, "%s=%llu", key, (unsigned long long)val);
    if (n <= 0 || n >= (int)sizeof buf) return -4;
    Wal w;
    if (wal_open(&w, db->wal_path) != 0) return -5;
    if (wal_append(&w, buf, (uint32_t)n, sync_now) != 0) { wal_close(&w); return -6; }
    wal_close(&w);
    return put_raw(db, key, val);
}

int kv_get(Kv *db, const char *key, uint64_t *out) {
    if (!db || !key) return -1;
    uint32_t i = hash(key) & (db->cap - 1);
    for (uint32_t n = 0; n < db->cap; ++n) {
        KvSlot *s = &db->slots[(i + n) & (db->cap - 1)];
        if (!s->used) return 1;
        if (strcmp(s->key, key) == 0) { if (out) *out = s->val; return 0; }
    }
    return 1;
}

static int replay_cb(const void *buf, uint32_t len, void *ctx) {
    Kv *db = (Kv *)ctx;
    (void)len;
    const char *s = (const char *)buf;
    const char *eq = strchr(s, '=');
    if (!eq) return 1;
    char key[128];
    size_t klen = (size_t)(eq - s);
    if (klen >= sizeof key) return 2;
    memcpy(key, s, klen); key[klen] = 0;
    return put_raw(db, key, strtoull(eq + 1, NULL, 10)) == 0 ? 0 : 3;
}

int kv_recover(Kv *db) {
    if (!db) return -1;
    return wal_recover(db->wal_path, replay_cb, db, NULL, NULL);
}

int kv_close(Kv *db) {
    if (!db) return -1;
    for (uint32_t i = 0; i < db->cap; ++i) if (db->slots[i].used) free(db->slots[i].key);
    free(db->slots); free(db->wal_path);
    return 0;
}
