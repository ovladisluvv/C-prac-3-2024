#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10
    };
    long long sum_pos = 0, sum_neg = 0;

    for (int i = 1; i < argc; ++i) {
        errno = 0;
        char *cur_str;
        long long cur_num = strtol(argv[i], &cur_str, BASE);
        if (*cur_str || errno || cur_str == argv[1]) {
            exit(1);
        }
        if (cur_num > 0) {
            sum_pos += cur_num;
        } else {
            sum_neg += cur_num;
        }
    }

    printf("%lld\n%lld\n", sum_pos, sum_neg);

    return 0;
}
