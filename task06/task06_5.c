#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <limits.h>
#include <dirent.h>

char *
get_full_path(void)
{
    char *ans_path = calloc(PATH_MAX + 1, sizeof(*ans_path));
    struct stat val_cur, val_root;
    if (lstat(".", &val_cur) < 0) {
        fprintf(stderr, "lstat error");
        exit(1);
    }
    if (lstat("/", &val_root) < 0) {
        fprintf(stderr, "lstat error");
        exit(1);
    }
    if (val_cur.st_ino == val_root.st_ino) {
        ans_path[0] = '/';
    } else {
        while (val_cur.st_ino != val_root.st_ino) {
            DIR *d = opendir("..");
            struct dirent *dd;
            struct stat val_prev;
            char prev_path[PATH_MAX];
            while ((dd = readdir(d)) != NULL) {
                snprintf(prev_path, PATH_MAX, "../%s", dd->d_name);
                if (lstat(prev_path, &val_prev) < 0) {
                    continue;
                }
                if (val_cur.st_ino == val_prev.st_ino) {
                    char temp_str[PATH_MAX] = "/";
                    strcat(temp_str, dd->d_name);
                    strcat(temp_str, ans_path);
                    strcpy(ans_path, temp_str);
                    break;
                }
            }
            closedir(d);
            chdir("..");
            lstat(".", &val_cur);
        }
    }
    return ans_path;
}

ssize_t
getcwd2(int fd, char *buf, size_t size)
{
    char *old_path = get_full_path();
    fchdir(fd);
    char *new_path = get_full_path();
    chdir(old_path);
    int new_len = strlen(new_path);
    if (size) {
        strncpy(buf, new_path, size - 1);
        buf[size - 1] = '\0';
    }
    free(old_path);
    free(new_path);
    return new_len;
}
