#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int
main(void)
{
    pid_t pid = 0, ppid = getpid();
    int num, status;
    if (!pid) {
        while (1) {
            if (!pid) {
                if (scanf("%d ", &num) != 1) {
                    exit(0);
                }
            } else {
                if (pid < 0) {
                    printf("-1\n");
                    exit(1);
                }
                wait(&status);

                if (!WIFEXITED(status)) {
                    exit(1);
                }

                if (!WEXITSTATUS(status)) {
                    printf("%d\n", num);
                }

                if (getpid() == ppid) {
                    exit(0);
                }

                exit(WEXITSTATUS(status));
            }
            pid = fork();
        }
    }
    wait(NULL);
    return 0;
}
