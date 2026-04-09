#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

void
sig_handler(int sig)
{
    enum
    {
        MAX_SIG_COUNT = 5
    };

    static int sig_count = 0;
    if (sig_count == MAX_SIG_COUNT) {
        exit(0);
    }

    printf("%d\n", sig_count++);
    fflush(stdout);
}

int
main(void)
{
    sigaction(SIGHUP, &(struct sigaction){.sa_handler = sig_handler, .sa_flags = SA_RESTART}, NULL);

    printf("%d\n", getpid());
    fflush(stdout);

    for (;;) {
        pause();
    }

    return 0;
}
