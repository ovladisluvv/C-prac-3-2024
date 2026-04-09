#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    enum
    {
        PERCENTAGE_BASE = 100,
        PRECISION_SCALE = 10000
    };
    char *cur_str;
    errno = 0;
    double cur_rate = strtod(argv[1], &cur_str) * PRECISION_SCALE;
    if (*cur_str || errno || cur_str == argv[1]) {
        exit(1);
    }
    for (int i = 2; i < argc; ++i) {
        errno = 0;
        double cur_change = strtod(argv[i], &cur_str);
        if (*cur_str || errno) {
            exit(1);
        }
        cur_rate *= ((PERCENTAGE_BASE + cur_change) / PERCENTAGE_BASE);
        cur_rate = round(cur_rate);
    }
    cur_rate /= PRECISION_SCALE;
    printf("%.4lf\n", cur_rate);
    return 0;
}
