#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <linux/limits.h>

const char CHECK_STR[] = ".exe";

int
suf_check(char *str)
{
    int str_offset = strlen(str) - sizeof(CHECK_STR) + 1;
    return str_offset > 0 && !strcmp(str + str_offset, CHECK_STR);
}

int
main(int argc, char **argv)
{
    char dir_path[PATH_MAX];
    strcpy(dir_path, argv[1]);
    DIR *d = opendir(dir_path);
    if (d == NULL) {
        exit(1);
        fprintf(stderr, "opendir error\n");
    }
    struct dirent *dd;
    char str[PATH_MAX];
    const char temp_str[] = "/";
    unsigned long long count = 0;
    while ((dd = readdir(d)) != NULL) {
        struct stat val;
        strcpy(str, dir_path);
        strcat(str, temp_str);
        strcat(str, dd->d_name);
        if (!stat(str, &val) && S_ISREG(val.st_mode) && !access(str, X_OK) && suf_check(str)) {
            ++count;
        }
    }
    printf("%llu\n", count);
    closedir(d);
    return 0;
}
