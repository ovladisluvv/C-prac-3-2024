#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    errno = 0;
    int fd = open(argv[1], O_RDWR);
    if (fd == -1 || errno) {
        fprintf(stderr, "open error\n");
    }
    struct stat val;
    if (fstat(fd, &val) < 0 || errno) {
        fprintf(stderr, "fstat error\n");
        exit(1);
    }

    if (val.st_size > 0) {
        long long cur_num, cur_min = LLONG_MAX;
        unsigned min_ind = 0, cur_ind = 0;
        ssize_t check = read(fd, &cur_num, sizeof(cur_num));
        if ((check > 0 && check != sizeof(cur_num)) || errno) {
            fprintf(stderr, "read error\n");
            exit(1);
        }

        while (check > 0) {
            if (cur_num < cur_min) {
                cur_min = cur_num;
                min_ind = cur_ind;
            }
            ++cur_ind;
            check = read(fd, &cur_num, sizeof(cur_num));
            if ((check > 0 && check != sizeof(cur_num)) || errno) {
                fprintf(stderr, "read error\n");
                exit(1);
            }
        }

        if (cur_min != LLONG_MIN) {
            cur_min = -cur_min;
        }

        if (lseek(fd, min_ind * sizeof(cur_min), SEEK_SET) < 0 || errno) {
            fprintf(stderr, "lseek error\n");
            exit(1);
        }

        if (write(fd, &cur_min, sizeof(cur_min)) != sizeof(cur_min) || errno) {
            fprintf(stderr, "write error\n");
            exit(1);
        }
    }

    close(fd);
    return 0;
}
