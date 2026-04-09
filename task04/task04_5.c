#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int
get_square_sum(unsigned long long x, long mod)
{
    unsigned long long temp = x * (x + 1) * (2 * x + 1) / 6;
    return (int) (temp % mod);
}

int
main(int argc, char **argv)
{
    enum
    {
        BIT_MASK = 0x01,
        BIT_OFFSET = 1,
        BASE = 10
    };
    errno = 0;
    int fd_in = open(argv[1], O_RDONLY);
    if (fd_in == -1 || errno) {
        fprintf(stderr, "open error\n");
        exit(1);
    }

    int fd_out = open(argv[2], O_WRONLY | O_TRUNC | O_CREAT, 0600);
    if (fd_out == -1 || errno) {
        fprintf(stderr, "open error\n");
        exit(1);
    }

    char *cur_str;
    long mod = strtol(argv[3], &cur_str, BASE);
    if (*cur_str || errno) {
        fprintf(stderr, "strtol error\n");
        exit(1);
    }

    unsigned long long x = 0;
    int to_write;
    unsigned char bit_arr;
    ssize_t check = read(fd_in, &bit_arr, sizeof(bit_arr));
    if ((check > 0 && check != sizeof(bit_arr)) || errno) {
        fprintf(stderr, "read error\n");
        exit(1);
    }

    while (check > 0) {
        for (int i = 0; i < CHAR_BIT; ++i) {
            ++x;
            if (bit_arr & BIT_MASK) {
                to_write = get_square_sum(x, mod);
                if (write(fd_out, &to_write, sizeof(to_write)) != sizeof(to_write) || errno) {
                    fprintf(stderr, "write error\n");
                    exit(1);
                }
            }
            bit_arr >>= BIT_OFFSET;
        }
        check = read(fd_in, &bit_arr, sizeof(bit_arr));
        if ((check > 0 && check != sizeof(bit_arr)) || errno) {
            fprintf(stderr, "read error\n");
            exit(1);
        }
    }

    close(fd_in);
    close(fd_out);
    return 0;
}
