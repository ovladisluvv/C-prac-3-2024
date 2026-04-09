#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    errno = 0;

    int fd[2];
    if (pipe(fd) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid1) {
        if (dup2(fd[1], STDOUT_FILENO) == -1 || errno) {
            fprintf(stderr, "dup2 error\n");
            exit(1);
        }
        close(fd[0]);
        close(fd[1]);

        pid_t pid2 = fork();
        if (pid2 == -1 || errno) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid2) {
            int fd_in = open(argv[4], O_RDONLY);
            if (fd_in == -1 || errno) {
                fprintf(stderr, "open error\n");
                exit(1);
            }
            if (dup2(fd_in, STDIN_FILENO) == -1 || errno) {
                close(fd_in);
                fprintf(stderr, "dup2 error\n");
                exit(1);
            }
            close(fd_in);
            execlp(argv[1], argv[1], NULL);
            fprintf(stderr, "execlp error\n");
            _exit(1);
        }

        int status;
        wait(&status);
        if (WIFEXITED(status) && !WEXITSTATUS(status)) {
            pid_t pid3 = fork();
            if (pid3 == -1 || errno) {
                fprintf(stderr, "fork error\n");
                exit(1);
            } else if (!pid3) {
                execlp(argv[2], argv[2], NULL);
                fprintf(stderr, "execlp error\n");
                _exit(1);
            } else {
                waitpid(pid3, &status, 0);
            }
        }
    } else {
        close(fd[1]);
        pid_t pid4 = fork();
        if (pid4 == -1 || errno) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid4) {
            if (dup2(fd[0], STDIN_FILENO) == -1 || errno) {
                fprintf(stderr, "dup2 error\n");
                exit(1);
            }
            close(fd[0]);

            int fd = open(argv[5], O_WRONLY | O_CREAT | O_APPEND, 0660);
            if (fd == -1 || errno) {
                fprintf(stderr, "open error\n");
                exit(1);
            }
            if (dup2(fd, STDOUT_FILENO) == -1 || errno) {
                close(fd);
                fprintf(stderr, "dup2 error\n");
                exit(1);
            }
            close(fd);

            execlp(argv[3], argv[3], NULL);
            fprintf(stderr, "execlp error\n");
            _exit(1);
        }
        close(fd[0]);
        while (wait(NULL) != -1)
            ;
    }

    return 0;
}
