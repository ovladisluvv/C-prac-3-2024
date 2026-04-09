#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

void
kill_procs(pid_t *pid_arr, int proc_count)
{
    for (int i = 0; i < proc_count; ++i) {
        kill(pid_arr[i], SIGKILL);
        waitpid(pid_arr[i], NULL, 0);
    }
    free(pid_arr);
    _exit(1);
}

int
main(int argc, char **argv)
{
    errno = 0;

    if (argc == 2) {
        pid_t pid = fork();
        if (pid == -1 || errno) {
            exit(1);
        } else if (!pid) {
            execlp(argv[1], argv[1], NULL);
            _exit(1);
        }
        wait(NULL);
    } else if (argc > 2) {
        int fd1[2];
        if (pipe(fd1) == -1 || errno) {
            exit(1);
        }

        pid_t *pid_arr = calloc(argc - 1, sizeof(*pid_arr));
        pid_arr[0] = fork();
        if (pid_arr[0] == -1 || errno) {
            kill_procs(pid_arr, 0);
        } else if (!pid_arr[0]) {
            dup2(fd1[1], STDOUT_FILENO);

            close(fd1[0]);
            close(fd1[1]);

            execlp(argv[1], argv[1], NULL);
            kill_procs(pid_arr, 0);
        }

        int fd2[2];
        memcpy(fd2, fd1, sizeof(fd1));

        for (int i = 1; i < argc - 2; ++i) {
            if (pipe(fd2) == -1) {
                kill_procs(pid_arr, i);
            }
            pid_arr[i] = fork();
            if (pid_arr[i] == -1 || errno) {
                kill_procs(pid_arr, i);
            } else if (!pid_arr[i]) {
                if (fd1[0] != STDIN_FILENO) {
                    dup2(fd1[0], STDIN_FILENO);
                }
                if (fd2[1] != STDOUT_FILENO) {
                    dup2(fd2[1], STDOUT_FILENO);
                }
                close(fd1[0]);
                close(fd1[1]);
                close(fd2[0]);
                close(fd2[1]);

                execlp(argv[i + 1], argv[i + 1], NULL);
                kill_procs(pid_arr, 0);
            }
            close(fd1[0]);
            close(fd1[1]);
            fd1[0] = fd2[0];
            fd1[1] = fd2[1];
        }

        pid_arr[argc - 2] = fork();
        if (pid_arr[argc - 2] == -1 || errno) {
            kill_procs(pid_arr, argc - 2);
        } else if (!pid_arr[argc - 2]) {
            dup2(fd2[0], STDIN_FILENO);

            close(fd2[0]);
            close(fd2[1]);

            execlp(argv[argc - 1], argv[argc - 1], NULL);
            kill_procs(pid_arr, 0);
        }

        close(fd2[0]);
        close(fd2[1]);

        for (int i = 0; i < argc - 1; ++i) {
            waitpid(pid_arr[i], NULL, 0);
        }

        free(pid_arr);
    }

    return 0;
}
