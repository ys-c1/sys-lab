#ifndef SEGREAD_H
#define SEGREAD_H
#include <stdint.h>
typedef struct { int fd; uint64_t size; uint64_t pos; } SegReader;
int segr_open(SegReader *r, const char *path);
int segr_read(SegReader *r, void *buf, uint32_t len);
int segr_seek(SegReader *r, uint64_t pos);
void segr_close(SegReader *r);
#endif
