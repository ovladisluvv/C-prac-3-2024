#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int
compare(const void *a, const void *b)
{
    return strcmp(*(char **) a, *(char **) b);
}

int
main(int argc, char **argv)
{
    char **buf = calloc(argc, sizeof(*buf));
    char *run_name = calloc(strlen(argv[0]), sizeof(*run_name));
    strcpy(run_name, argv[0]);
    qsort(argv, argc, sizeof(*buf), compare);
    int count = 0;

    for (int i = argc - 1; i >= 0; --i) {
        int flag = 1;
        struct stat val1;
        if (!stat(argv[i], &val1) && strcmp(argv[i], run_name)) {
            for (int j = 0; j < count; ++j) {
                struct stat val2;
                if (!stat(buf[j], &val2)) {
                    if (!strcmp(buf[j], argv[i]) || val1.st_ino == val2.st_ino || access(argv[i], F_OK) == -1) {
                        flag = 0;
                        break;
                    }
                }
            }
            if (flag) {
                buf[count] = calloc(strlen(argv[i]), sizeof(**buf));
                strcpy(buf[count++], argv[i]);
            }
        }
    }

    for (int i = count - 1; i >= 0; --i) {
        puts(buf[i]);
        free(buf[i]);
    }

    free(buf);
    return 0;
}
