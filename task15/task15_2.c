#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <errno.h>

char cur_byte, got_bit, pos = 7;

void
handler(int sig)
{
    if (sig == SIGUSR1 || sig == SIGUSR2) {
        char cur_bit;

        if (sig == SIGUSR1) {
            cur_bit = 0;
        } else {
            cur_bit = 1;
        }

        cur_byte |= cur_bit << pos;
        --pos;

        if (pos < 0) {
            printf("%c", cur_byte);
            fflush(stdout);
            pos = 7;
            cur_byte = 0;
        }

        kill(0, SIGALRM);
    }

    if (sig == SIGALRM) {
        got_bit = 1;
    }

    if (sig == SIGIO) {
        fflush(stdout);
        exit(0);
    }
}

int
main(int argc, char **argv)
{
    sigaction(SIGUSR1, &(struct sigaction){.sa_handler = handler, .sa_flags = SA_RESTART}, NULL);
    sigaction(SIGUSR2, &(struct sigaction){.sa_handler = handler, .sa_flags = SA_RESTART}, NULL);
    sigaction(SIGALRM, &(struct sigaction){.sa_handler = handler, .sa_flags = SA_RESTART}, NULL);
    sigaction(SIGIO, &(struct sigaction){.sa_handler = handler, .sa_flags = SA_RESTART}, NULL);

    errno = 0;

    pid_t pid1, pid2;
    if ((pid1 = fork()) == -1 || errno) {
        exit(1);
    } else if (!pid1) {
        signal(SIGALRM, SIG_IGN);
        kill(0, SIGALRM);
        for (;;)
            ;
    }

    if ((pid2 = fork()) == -1 || errno) {
        exit(1);
    } else if (!pid2) {
        while (!got_bit) {
            pause();
        }

        int fd = open(argv[1], O_RDONLY);
        char cur_char;
        while (read(fd, &cur_char, sizeof(cur_char))) {
            for (int i = 7; i > -1; i--) {
                got_bit = 0;
                if ((cur_char >> i) & 1u) {
                    kill(pid1, SIGUSR2);
                } else {
                    kill(pid1, SIGUSR1);
                }
                while (!got_bit) {
                    pause();
                }
            }
        }

        kill(pid1, SIGIO);
        close(fd);
        exit(0);
    }

    signal(SIGALRM, SIG_IGN);
    while (wait(NULL) != -1)
        ;

    return 0;
}
