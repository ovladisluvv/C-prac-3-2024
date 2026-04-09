#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/signal.h>
#include <sys/wait.h>

volatile int cur_prime_num;

void
SIGINT_handler(int sig)
{
    enum
    {
        MAX_SIG_COUNT = 3
    };
    static int count = 0;
    if (count++ == MAX_SIG_COUNT) {
        exit(0);
    }
    printf("%d\n", cur_prime_num);
    fflush(stdout);
}

void
SIGTERM_handler(int sig)
{
    exit(0);
}

int
is_prime(long long num)
{
    if (num == 2) {
        return 1;
    }

    if (num < 2 || !(num % 2)) {
        return 0;
    }

    for (int i = 3; i < sqrt(num) + 1; ++i) {
        if (!(num % i)) {
            return 0;
        }
    }

    return 1;
}

int
main(void)
{
    sigaction(SIGINT, &(struct sigaction){.sa_handler = SIGINT_handler, .sa_flags = SA_RESTART}, NULL);
    sigaction(SIGTERM, &(struct sigaction){.sa_handler = SIGTERM_handler, .sa_flags = SA_RESTART}, NULL);

    int low, high;
    scanf("%d %d", &low, &high);

    printf("%d\n", getpid());
    fflush(stdout);

    for (long long i = low; i < high; ++i) {
        if (is_prime(i)) {
            cur_prime_num = i;
        }
    }

    printf("-1\n");
    fflush(stdout);

    return 0;
}
