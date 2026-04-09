#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <limits.h>
#include <sys/stat.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    enum
    {
        MAX_EXPR_LEN = 13
    };
    errno = 0;

    char f_name[NAME_MAX];
    char prog_name[NAME_MAX];
    int fd_rand = open("/dev/urandom", O_RDONLY);
    unsigned long long rand_num;
    if (read(fd_rand, &rand_num, sizeof(rand_num)) != sizeof(rand_num) || errno) {
        fprintf(stderr, "read error\n");
        exit(1);
    }
    close(fd_rand);

    pid_t pid = getpid();
    snprintf(prog_name, sizeof(prog_name), "prog_%d_%llu", pid, rand_num);
    snprintf(f_name, sizeof(f_name), "prog_%d_%llu.c", pid, rand_num);

    char *temp_dir = getenv("XDG_RUNTIME_DIR");
    if (temp_dir == NULL) {
        temp_dir = getenv("TMPDIR");
    }
    if (temp_dir == NULL) {
        temp_dir = "/tmp";
    }

    char f_path[PATH_MAX];
    snprintf(f_path, sizeof(f_path), "%s/%s", temp_dir, f_name);

    char prog_path[PATH_MAX];
    snprintf(prog_path, sizeof(prog_path), "%s/%s", temp_dir, prog_name);

    int fd = creat(f_path, 0500);
    if (fd == -1 || errno) {
        fprintf(stderr, "creat error\n");
        exit(1);
    }

    const char mode[] = "w";
    FILE *f = fdopen(fd, mode);

    const char start_str[] =
        "#include<stdio.h>\n#include <stdlib.h>\nint\nmain(int argc, char **argv)\n{\nenum\n{\nBASE = 10,\nreject = "
        "0,\nsummon = 1,\ndisqualify = 2\n};\nchar res_arr[][11] = {\"reject\", \"summon\", \"disqualify\"};\nfor (int "
        "i = 0; i < argc - 1; ++i) {\nint x = strtol(argv[i], NULL, BASE);\nint res = ";
    const char end_str[] = ";\nputs(res_arr[res]);\n}\nreturn 0;\n}";

    fprintf(f, "%s", start_str);
    fprintf(f, "%s", argv[1]);
    fprintf(f, "%s", end_str);

    fclose(f);
    chmod(f_path, 0500);

    pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        execlp("gcc", "gcc", f_path, "-o", prog_path, NULL);
        fprintf(stderr, "execlp error\n");
        exit(1);
    }

    wait(NULL);

    int size = 1;
    int cur_size = 0;
    char **arg_arr = calloc(size, size * sizeof(*arg_arr));

    arg_arr[cur_size] = calloc(1, MAX_EXPR_LEN * sizeof(**arg_arr));
    char *check = fgets(arg_arr[cur_size++], MAX_EXPR_LEN * sizeof(**arg_arr), stdin);
    while (check != NULL) {
        if (cur_size == size) {
            size *= 2;
            ++size;
            arg_arr = realloc(arg_arr, size * sizeof(*arg_arr));
        }
        arg_arr[cur_size] = calloc(1, MAX_EXPR_LEN * sizeof(**arg_arr));
        check = fgets(arg_arr[cur_size++], MAX_EXPR_LEN * sizeof(**arg_arr), stdin);
    }

    pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        execv(prog_path, arg_arr);
        fprintf(stderr, "execv error\n");
        exit(1);
    }

    wait(NULL);

    for (int i = 0; i < cur_size; ++i) {
        free(arg_arr[i]);
    }
    free(arg_arr);
    remove(f_path);
    remove(prog_path);
    return 0;
}
