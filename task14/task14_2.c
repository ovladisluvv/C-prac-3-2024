#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

enum
{
    ADD = 0,
    MUL = 1
};

volatile int mode = ADD;

void
SIGINT_handler(int sig)
{
    mode = ADD;
}

void
SIGQUIT_handler(int sig)
{
    mode = MUL;
}

int
main(void)
{
    sigaction(SIGINT, &(struct sigaction){.sa_handler = SIGINT_handler, .sa_flags = SA_RESTART}, NULL);
    sigaction(SIGQUIT, &(struct sigaction){.sa_handler = SIGQUIT_handler, .sa_flags = SA_RESTART}, NULL);

    printf("%d\n", getpid());
    fflush(stdout);

    int cur_num;
    unsigned sum = 0;

    while (scanf("%d", &cur_num) != EOF) {
        if (mode == ADD) {
            sum += cur_num;
        } else {
            sum *= cur_num;
        }

        printf("%u\n", sum);
        fflush(stdout);
    }

    return 0;
}
