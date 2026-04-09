#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int
main(int argc, char **argv)
{
    enum
    {
        MASK = 0b1111111111
    };
    unsigned long long ans_size = 0;
    for (int i = 1; i < argc; ++i) {
        struct stat file;
        if (!lstat(argv[i], &file) && ((file.st_size & MASK) == 0) && S_ISREG(file.st_mode) && file.st_nlink == 1) {
            ans_size += file.st_size;
        }
    }
    printf("%llu\n", ans_size);
    return 0;
}
