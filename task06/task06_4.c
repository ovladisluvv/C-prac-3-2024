#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>
#include <linux/limits.h>

void
dir_through(char *dir_path, int z, int pref_len, int depth)
{
    if (depth == 4) {
        return;
    }
    DIR *d = opendir(dir_path);
    if (d == NULL) {
        return;
    }
    struct dirent *dd;
    struct stat val;
    char cur_path[PATH_MAX];
    char slash[] = "/";
    while ((dd = readdir(d)) != NULL) {
        errno = 0;
        int cur_len = strlen(dir_path) + sizeof(slash) + strlen(dd->d_name);
        if (snprintf(cur_path, cur_len, "%s%s%s", dir_path, slash, dd->d_name) == cur_len - 1 &&
            !lstat(cur_path, &val) && !errno && strcmp(dd->d_name, ".") && strcmp(dd->d_name, "..")) {
            if (S_ISDIR(val.st_mode)) {
                dir_through(cur_path, z, pref_len, depth + 1);
            } else if (S_ISREG(val.st_mode) && !access(cur_path, R_OK) && val.st_size <= z) {
                printf("%s\n", cur_path + pref_len + 1);
            }
        }
    }
    closedir(d);
}

int
main(int argc, char **argv)
{
    unsigned long long z;
    sscanf(argv[2], "%llu", &z);
    dir_through(argv[1], z, strlen(argv[1]), 0);
    return 0;
}
