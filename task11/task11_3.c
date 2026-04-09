#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdint.h>

int
main(void)
{
    enum
    {
        PROCESS_AMOUNT = 3,
        MAX_STR_SIZE = 9,
        BASE = 10
    };
    pid_t pid[PROCESS_AMOUNT];
    char num_str[MAX_STR_SIZE] = {0};

    for (int i = 0; i < PROCESS_AMOUNT; ++i) {
        pid[i] = fork();

        if (!pid[i]) {
            read(STDIN_FILENO, num_str, sizeof(num_str) - 1);
            int num = strtol(num_str, NULL, BASE);
            printf("%d %d\n", i + 1, num * num);
            fflush(stdout);
            exit(0);
        }
    }

    int status;
    for (int i = 0; i < PROCESS_AMOUNT; ++i) {
        waitpid(pid[i], &status, 0);
    }

    return 0;
}
