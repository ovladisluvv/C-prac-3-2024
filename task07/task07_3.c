#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <limits.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    char dir1_path[PATH_MAX], dir2_path[PATH_MAX], temp_str[] = "/";
    strcpy(dir1_path, argv[1]);
    strcpy(dir2_path, argv[2]);
    unsigned long long total_size = 0;
    errno = 0;
    DIR *d1 = opendir(argv[1]);
    if (d1 == NULL || errno) {
        fprintf(stderr, "opendir error");
        return -1;
    }

    struct dirent *dd;
    while ((dd = readdir(d1)) != NULL) {
        char full_path1[PATH_MAX], full_path2[PATH_MAX];
        strcpy(full_path1, dir1_path);
        strcat(full_path1, temp_str);
        strcat(full_path1, dd->d_name);
        strcpy(full_path2, dir2_path);
        strcat(full_path2, temp_str);
        strcat(full_path2, dd->d_name);

        struct stat val1, val2;
        if (stat(full_path2, &val2) != -1) {
            if (!access(full_path1, W_OK) && lstat(full_path1, &val1) != -1 && S_ISREG(val1.st_mode)) {
                if ((val1.st_ino == val2.st_ino) && (val1.st_dev == val2.st_dev)) {
                    total_size += val1.st_size;
                }
            }
        }
    }
    closedir(d1);
    printf("%llu\n", total_size);

    return 0;
}
