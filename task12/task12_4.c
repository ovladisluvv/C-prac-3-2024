#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/stat.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    char f_name[NAME_MAX];
    int fd_rand = open("/dev/urandom", O_RDONLY);
    unsigned long long rand_num;
    if (read(fd_rand, &rand_num, sizeof(rand_num)) != sizeof(rand_num) || errno) {
        fprintf(stderr, "read error\n");
        exit(1);
    }

    pid_t pid = getpid();
    if (snprintf(f_name, sizeof(f_name), "script_%d_%llu", pid, rand_num) >= sizeof(f_name)) {
        fprintf(stderr, "snprintf error - truncated\n");
        exit(1);
    }

    char *temp_dir = getenv("XDG_RUNTIME_DIR");
    if (temp_dir == NULL) {
        temp_dir = getenv("TMPDIR");
    }
    if (temp_dir == NULL) {
        temp_dir = "/tmp";
    }

    char cur_path[PATH_MAX];
    if (snprintf(cur_path, sizeof(cur_path), "%s/%s", temp_dir, f_name) >= sizeof(cur_path)) {
        fprintf(stderr, "snprintf error - truncated\n");
        exit(1);
    }

    errno = 0;
    int fd = open(cur_path, O_CREAT | O_WRONLY | O_EXCL, 0500);
    while (fd == -1 || errno) {
        if (errno == EEXIST) {
            if (read(fd_rand, &rand_num, sizeof(rand_num)) != sizeof(rand_num) || errno) {
                fprintf(stderr, "read error\n");
                exit(1);
            }

            if (snprintf(f_name, sizeof(f_name), "script_%d_%llu", pid, rand_num) >= sizeof(f_name)) {
                fprintf(stderr, "snprintf error - truncated\n");
                exit(1);
            }

            if (snprintf(cur_path, sizeof(cur_path), "%s/%s", temp_dir, f_name) >= sizeof(cur_path)) {
                fprintf(stderr, "snprintf error - truncated\n");
                exit(1);
            }

            fd = open(cur_path, O_CREAT | O_WRONLY | O_EXCL, 0500);
        } else {
            fprintf(stderr, "open error\n");
            exit(1);
        }
    }
    close(fd_rand);

    const char mode[] = "w";
    FILE *f = fdopen(fd, mode);

    const char start_str[] = "#! /usr/bin/python3\nfrom os import remove\nprint(";
    const char end_str[] = ")\nremove(__file__)";

    fprintf(f, "%s", start_str);
    for (int i = 1; i < argc - 1; ++i) {
        fprintf(f, "%s*", argv[i]);
    }
    fprintf(f, "%s", argv[argc - 1]);
    fprintf(f, "%s", end_str);

    fclose(f);
    chmod(cur_path, 0500);

    if (execlp(cur_path, f_name, NULL) == -1 || errno) {
        fprintf(stderr, "execlp error\n");
    }

    remove(cur_path);
    return 0;
}
