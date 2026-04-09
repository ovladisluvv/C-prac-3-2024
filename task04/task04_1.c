#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    enum
    {
        BIT_MASK = 0x0F
    };
    int fd = open(argv[1], O_WRONLY | O_TRUNC | O_CREAT, S_IRUSR | S_IWUSR);
    unsigned int ans;
    char buf[4];
    while (scanf("%u", &ans) != EOF) {
        errno = 0;
        buf[3] = ans;
        buf[2] = ans >> 8 & BIT_MASK;
        buf[1] = ans >> 12;
        buf[0] = ans >> 20;
        if (write(fd, buf, sizeof(buf)) != sizeof(buf) || errno) {
            fprintf(stderr, "write error\n");
            exit(1);
        }
    }
    close(fd);
    return 0;
}
