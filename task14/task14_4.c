#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

long long limit, cur_num;
int fd[2];
pid_t sibling_pid;
int id;

void
sig_handler(int sig)
{
    errno = 0;
    if (read(fd[0], &cur_num, sizeof(cur_num)) != sizeof(cur_num) || errno) {
        fprintf(stderr, "read error\n");
        exit(1);
    }
    if (cur_num < limit) {
        printf("%d %lld\n", id, cur_num++);
        fflush(stdout);

        if (write(fd[1], &cur_num, sizeof(cur_num)) != sizeof(cur_num) || errno) {
            fprintf(stderr, "write error\n");
            exit(1);
        }

        kill(sibling_pid, SIGUSR1);
    } else {
        if (write(fd[1], &cur_num, sizeof(cur_num)) != sizeof(cur_num) || errno) {
            fprintf(stderr, "write error\n");
            exit(1);
        }

        kill(sibling_pid, SIGUSR1);

        close(fd[0]);
        close(fd[1]);
        exit(0);
    }
}

int
main(int argc, char **argv)
{
    sigaction(SIGUSR1, &(struct sigaction){.sa_handler = sig_handler, .sa_flags = SA_RESTART}, NULL);
    enum
    {
        BASE = 10,
        FIRST_SON_ID = 1,
        SECOND_SON_ID = 2
    };
    errno = 0;

    limit = strtoll(argv[1], NULL, BASE);
    if (errno) {
        fprintf(stderr, "strtoll error\n");
        exit(1);
    }

    if (pipe(fd) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid1) {
        if (read(fd[0], &sibling_pid, sizeof(sibling_pid)) != sizeof(sibling_pid) || errno) {
            fprintf(stderr, "read error\n");
            exit(1);
        }

        id = FIRST_SON_ID;
        raise(SIGUSR1);
    } else {
        pid_t pid2 = fork();
        if (pid2 == -1 || errno) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid2) {
            sibling_pid = pid1;
            id = SECOND_SON_ID;
            pid_t son2_pid = getpid();
            long long first_num = 1;
            if (write(fd[1], &son2_pid, sizeof(son2_pid)) != sizeof(son2_pid) || errno) {
                fprintf(stderr, "write error\n");
                exit(1);
            }
            if (write(fd[1], &first_num, sizeof(first_num)) != sizeof(first_num) || errno) {
                fprintf(stderr, "write error\n");
                exit(1);
            }
        } else {
            close(fd[0]);
            close(fd[1]);

            while (wait(NULL) != -1)
                ;

            printf("Done\n");
            fflush(stdout);

            return 0;
        }
    }

    for (;;) {
        pause();
    }

    return 0;
}
