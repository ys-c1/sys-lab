#ifndef KV_H
#define KV_H
#include <stdint.h>
typedef struct { char *key; uint64_t val; int used; } KvSlot;
typedef struct { KvSlot *slots; uint32_t cap; uint32_t used; char *wal_path; } Kv;
int kv_open(Kv *db, const char *wal_path, uint32_t cap);
int kv_put(Kv *db, const char *key, uint64_t val, int sync_now);
int kv_get(Kv *db, const char *key, uint64_t *out);
int kv_recover(Kv *db);
int kv_close(Kv *db);
#endif
