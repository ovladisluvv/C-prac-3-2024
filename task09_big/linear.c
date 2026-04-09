#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "random_source.h"

typedef struct
{
    RandomSource base;
    unsigned cur_num;
} LinearRandomSource;

double
linear_next(RandomSource *src)
{
    enum
    {
        MULTIPLICATOR = 1103515245,
        INCREMENT = 12345,
        MODULUS = 0x7FFFFFFF,
        UINT31_TO_DOUBLE = 0x80000000
    };

    LinearRandomSource *lsrc = (LinearRandomSource *) src;
    lsrc->cur_num = (MULTIPLICATOR * lsrc->cur_num + INCREMENT) & MODULUS;
    return (double) lsrc->cur_num / UINT31_TO_DOUBLE;
}

RandomSource *
linear_destroy(RandomSource *src)
{
    free(src);
    return NULL;
}

RandomSourceOperations linear_ops = {.destroy = linear_destroy, .next = linear_next};

RandomSource *
random_linear_factory(const char *params)
{
    enum
    {
        BASE = 10,
        MODULUS = 0x7FFFFFFF
    };

    LinearRandomSource *lsrc = (LinearRandomSource *) calloc(1, sizeof(LinearRandomSource));
    if (!lsrc) {
        fprintf(stderr, "calloc error\n");
        exit(1);
    }

    errno = 0;
    char *str_end;
    unsigned seed = (unsigned) strtoul(params, &str_end, BASE) & MODULUS;
    if (*str_end || errno) {
        fprintf(stderr, "strtoul error\n");
        exit(1);
    }

    lsrc->base.ops = &linear_ops;
    lsrc->cur_num = seed;

    return (RandomSource *) lsrc;
}
