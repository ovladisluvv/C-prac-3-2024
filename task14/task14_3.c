#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

void
file_exec(const char *filename)
{
    char proc_name[PATH_MAX];
    FILE *f = fopen(filename, "r");
    if (fgets(proc_name, sizeof(proc_name), f) == NULL) {
        fprintf(stderr, "fgets error\n");
        exit(1);
    }
    fclose(f);
    proc_name[strlen(proc_name) - 1] = '\0';
    execl(proc_name, proc_name, NULL);
    fprintf(stderr, "execl error\n");
    _exit(1);
}

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10,
        ARGC_OFFSET = 2
    };

    errno = 0;
    int N = strtol(argv[1], NULL, BASE);
    if (errno) {
        fprintf(stderr, "strtol error\n");
        exit(1);
    }

    const int proc_amount = argc - ARGC_OFFSET;
    pid_t *pid_arr = calloc(proc_amount, sizeof(*pid_arr));
    int success_count = 0;

    for (int i = 0; i < N; ++i) {
        pid_arr[i] = fork();

        if (pid_arr[i] == -1 || errno) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid_arr[i]) {
            file_exec(argv[i + ARGC_OFFSET]);
        }
    }

    int max_ind = N < proc_amount ? N : proc_amount;
    for (int i = 0; i < max_ind; ++i) {
        int status;
        waitpid(pid_arr[i], &status, 0);
        if (WIFEXITED(status) && !WEXITSTATUS(status)) {
            ++success_count;
        }
    }

    for (int i = N; i < proc_amount; ++i) {
        pid_arr[i] = fork();
        if (pid_arr[i] == -1 || errno) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid_arr[i]) {
            file_exec(argv[i + ARGC_OFFSET]);
        }

        int status;
        waitpid(pid_arr[i], &status, 0);
        if (WIFEXITED(status) && !WEXITSTATUS(status)) {
            ++success_count;
        }
    }

    printf("%d", success_count);
    fflush(stdout);

    return 0;
}
