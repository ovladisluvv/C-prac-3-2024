#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "mtwister.h"
#include "random_source.h"

typedef struct
{
    RandomSource base;
    MTRand cur_num;
} MTRandomSource;

double
mt_next(RandomSource *src)
{
    MTRandomSource *mtsrc = (MTRandomSource *) src;
    return genRand(&mtsrc->cur_num);
}

RandomSource *
mt_destroy(RandomSource *src)
{
    free(src);
    return NULL;
}

RandomSourceOperations mt_ops = {.destroy = mt_destroy, .next = mt_next};

RandomSource *
random_mt_factory(const char *params)
{
    enum
    {
        BASE = 10
    };

    MTRandomSource *mtsrc = (MTRandomSource *) calloc(1, sizeof(MTRandomSource));
    if (!mtsrc) {
        fprintf(stderr, "calloc error\n");
        exit(1);
    }

    errno = 0;
    char *str_end;
    unsigned seed = strtoul(params, &str_end, BASE);
    if (*str_end || errno) {
        fprintf(stderr, "strtoul error\n");
        exit(1);
    }

    mtsrc->base.ops = &mt_ops;
    mtsrc->cur_num = seedRand(seed);

    return (RandomSource *) mtsrc;
}
