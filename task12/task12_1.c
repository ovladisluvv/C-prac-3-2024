#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    errno = 0;
    pid_t pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        int fd1 = open(argv[2], O_RDONLY);
        if (fd1 == -1 || errno) {
            fprintf(stderr, "open error\n");
            _exit(42);
        }
        if (dup2(fd1, STDIN_FILENO) == -1 || errno) {
            close(fd1);
            fprintf(stderr, "dup2 error\n");
            _exit(42);
        }

        int fd2 = open(argv[3], O_WRONLY | O_CREAT | O_APPEND, 0660);
        if (fd2 == -1 || errno) {
            close(fd1);
            fprintf(stderr, "open error\n");
            _exit(42);
        }
        if (dup2(fd2, STDOUT_FILENO) == -1 || errno) {
            close(fd1);
            close(fd2);
            fprintf(stderr, "dup2 error\n");
            _exit(42);
        }

        int fd3 = creat(argv[4], 0660);
        if (fd3 == -1 || errno) {
            close(fd1);
            close(fd2);
            fprintf(stderr, "creat error\n");
            _exit(42);
        }
        if (dup2(fd3, STDERR_FILENO) == -1 || errno) {
            close(fd1);
            close(fd2);
            close(fd3);
            fprintf(stderr, "dup2 error\n");
            _exit(42);
        }

        close(fd1);
        close(fd2);
        close(fd3);
        execlp(argv[1], argv[1], NULL);
        fprintf(stderr, "execlp error\n");
        _exit(42);
    } else {
        int status = 0;
        waitpid(pid, &status, 0);
        printf("%d\n", status);
    }
    return 0;
}
