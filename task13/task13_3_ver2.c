#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int
return_check1(const char *arg, const char *file, int *pipe)
{
    pid_t pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        errno = 0;
        int fd = open(file, O_RDONLY);
        if (fd == -1 || errno) {
            fprintf(stderr, "open error\n");
            exit(1);
        }
        if (dup2(fd, STDIN_FILENO) == -1 || errno) {
            close(fd);
            fprintf(stderr, "dup2 error\n");
            exit(1);
        }
        close(fd);
        execlp(arg, arg, NULL);
        fprintf(stderr, "execlp error\n");
        _exit(1);
    }

    int status;
    waitpid(pid, &status, 0);

    return WIFEXITED(status) && !WEXITSTATUS(status);
}

int
return_check2(const char *arg, int *pipe)
{
    pid_t pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        if (dup2(pipe[1], STDOUT_FILENO) == -1 || errno) {
            fprintf(stderr, "dup2 error\n");
            exit(1);
        }
        close(pipe[0]);
        close(pipe[1]);

        execlp(arg, arg, NULL);
        fprintf(stderr, "execlp error\n");
        _exit(1);
    }

    int status;
    waitpid(pid, &status, 0);

    return WIFEXITED(status) && !WEXITSTATUS(status);
}

int
return_check3(const char *arg, const char *file, int *pipe)
{
    close(pipe[1]);
    pid_t pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        if (dup2(pipe[0], STDIN_FILENO) == -1 || errno) {
            fprintf(stderr, "dup2 error\n");
            exit(1);
        }
        close(pipe[0]);

        int fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0666);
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

        execlp(arg, arg, NULL);
        fprintf(stderr, "execlp error\n");
        _exit(1);
    }

    int status;
    waitpid(pid, &status, 0);

    return WIFEXITED(status) && !WEXITSTATUS(status);
}

int
main(int argc, char **argv)
{
    errno = 0;

    int fd[2];
    if (pipe(fd) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }

    return !((return_check1(argv[1], argv[4], fd) && return_check2(argv[2], fd)) | return_check3(argv[3], argv[5], fd));
}
