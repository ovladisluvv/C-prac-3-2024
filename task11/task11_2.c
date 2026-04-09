#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int
main(void)
{
    enum
    {
        GENERATIONS = 3
    };
    pid_t pid;

    for (int i = 1; i <= GENERATIONS; ++i) {
        if (i < GENERATIONS) {
            if ((pid = fork()) > 0) {
                wait(NULL);
                printf("%d", i);

                if (i == 1) {
                    putchar('\n');
                } else {
                    putchar(' ');
                }
                
                exit(0);
            } else if (pid == -1) {
                fprintf(stderr, "fork error\n");
                exit(1);
            }
        } else {
            printf("%d ", i);
        }
    }

    return 0;
}
