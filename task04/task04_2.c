#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10,
        START = 1
    };

    errno = 0;
    int fd = open(argv[1], O_RDWR);
    if (fd < 0 || errno) {
        fprintf(stderr, "open error\n");
        exit(1);
    }
    struct stat val;
    if (fstat(fd, &val) < 0 || errno) {
        fprintf(stderr, "fstat error\n");
        exit(1);
    }

    char *cur_str;
    long n = strtol(argv[2], &cur_str, BASE);
    if (*cur_str || errno) {
        fprintf(stderr, "strrol error\n");
        exit(1);
    }

    double prev_num, cur_num;
    if (lseek(fd, 0, SEEK_SET) < 0 || errno) {
        fprintf(stderr, "lseek error\n");
        exit(1);
    }

    ssize_t check = read(fd, &prev_num, sizeof(prev_num));
    if ((check > 0 && check != sizeof(prev_num)) || errno) {
        fprintf(stderr, "read error\n");
        exit(1);
    }

    for (int i = START; i < n; ++i) {
        check = read(fd, &cur_num, sizeof(cur_num));
        if ((check > 0 && check != sizeof(cur_num)) || errno) {
            fprintf(stderr, "read error\n");
            exit(1);
        }
        if (check > 0) {
            if (lseek(fd, -sizeof(cur_num), SEEK_CUR) < 0 || errno) {
                fprintf(stderr, "read error\n");
                exit(1);
            }
            cur_num -= prev_num;
            if (write(fd, &cur_num, sizeof(cur_num)) != sizeof(cur_num) || errno) {
                fprintf(stderr, "write error\n");
                exit(1);
            }
            prev_num = cur_num;
        }
    }

    close(fd);
    return 0;
}
