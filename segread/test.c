#include "src/segread.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
static int fails = 0, checks = 0;
#define CK(c) do { ++checks; if (!(c)) { ++fails; printf("FAIL %d %s\n", __LINE__, #c); } } while (0)
int main(void) {
    const char *p = "/tmp/segread_t.bin";
    int fd = open(p, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "0123456789", 10);
    close(fd);
    SegReader r;
    CK(segr_open(&r, p) == 0);
    CK(r.size == 10);
    char buf[4] = {0};
    CK(segr_read(&r, buf, 4) == 0 && buf[0] == '0');
    CK(segr_read(&r, buf, 4) == 0 && buf[0] == '4');
    CK(segr_read(&r, buf, 8) == -2);
    CK(segr_seek(&r, 9) == 0);
    segr_close(&r);
    printf("%d checks, %d failures\n", checks, fails);
    return fails ? 1 : 0;
}
