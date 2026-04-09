#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <errno.h>
#include "random_source.h"

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10
    };

    if (argc != 4) {
        fprintf(stderr, "wrong amount of command line arguments\n");
        exit(1);
    }

    const char *generator_type = argv[1];

    errno = 0;
    char *str_end;
    int nums_count = (int) strtol(argv[2], &str_end, BASE);
    if (*str_end || errno) {
        fprintf(stderr, "strtoul error\n");
        exit(1);
    }

    const char *seed = argv[3];

    void *handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "dlopen error\n");
        exit(1);
    }

    RandomSource *(*factory)(const char *);
    if (!strcmp(generator_type, "linear")) {
        factory = dlsym(handle, "random_linear_factory");
    } else if (!strcmp(generator_type, "mt")) {
        factory = dlsym(handle, "random_mt_factory");
    } else {
        fprintf(stderr, "generator type error\n");
        dlclose(handle);
        exit(1);
    }

    if (!factory) {
        fprintf(stderr, "dlsym error\n");
        dlclose(handle);
        exit(1);
    }

    RandomSource *src = factory(seed);

    for (int i = 0; i < nums_count; ++i) {
        printf("%.10g\n", src->ops->next(src));
    }

    src->ops->destroy(src);
    dlclose(handle);

    return 0;
}
