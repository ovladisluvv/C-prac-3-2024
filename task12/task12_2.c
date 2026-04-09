#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int
return_check(const char *arg)
{
    pid_t pid = fork();
    if (pid == -1 || errno) {
        fprintf(stderr, "fork error\n");
        return 0;
    } else if (!pid) {
        execlp(arg, arg, NULL);
        fprintf(stderr, "execlp error\n");
        _exit(1);
    } else {
        int status;
        wait(&status);
        return WIFEXITED(status) && !WEXITSTATUS(status);
    }
}

int
main(int argc, char **argv)
{
    return !((return_check(argv[1]) || return_check(argv[2])) && return_check(argv[3]));
}
