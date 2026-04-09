#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    int fd = open(argv[1], O_RDWR);
    struct stat val;
    if (stat(argv[1], &val) == -1) {
        fprintf(stderr, "stat error\n");
        exit(1);
    }
    int cur_bit;
    while (scanf("%d", &cur_bit) != EOF) {
        if (cur_bit) {
            int flag = 0;
            if (cur_bit < 0) {
                flag = 1;
                cur_bit = abs(cur_bit);
            }
            cur_bit -= 1;
            int byte_num = cur_bit / 8;
            int bit_offset = cur_bit % 8;
            unsigned char mask = 1;
            mask <<= bit_offset;
            if (flag) {
                mask = ~mask;
            }
            if (cur_bit <= val.st_size * 8) {
                errno = 0;
                if (lseek(fd, byte_num, SEEK_SET) == -1 || errno) {
                    fprintf(stderr, "lseek error\n");
                    exit(1);
                }
                unsigned char cur_byte_to_change;
                if (read(fd, &cur_byte_to_change, sizeof(cur_byte_to_change)) != sizeof(cur_byte_to_change) || errno) {
                    fprintf(stderr, "read error\n");
                    exit(1);
                }
                if (flag) {
                    cur_byte_to_change &= mask;
                } else {
                    cur_byte_to_change |= mask;
                }
                if (lseek(fd, byte_num, SEEK_SET) == -1 || errno) {
                    fprintf(stderr, "lseek error\n");
                    exit(1);
                }
                if (write(fd, &cur_byte_to_change, sizeof(cur_byte_to_change)) != sizeof(cur_byte_to_change) || errno) {
                    fprintf(stderr, "write error\n");
                    exit(1);
                }
            }
        }
    }
    return 0;
}
