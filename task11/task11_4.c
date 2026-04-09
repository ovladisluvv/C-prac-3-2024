#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int
main(void)
{
    int n;
    scanf("%d", &n);
    pid_t pid;
    for (int i = 1; i <= n; ++i) {
        printf("%d", i);
        if (i < n) {
            putchar(' ');
            fflush(stdout);
            if ((pid = fork()) > 0) {
                wait(NULL);
                exit(0);
            } else if (pid == -1) {
                fprintf(stderr, "fork errpr\n");
                exit(1);
            }
        } else {
            putchar('\n');
        }
    }
    return 0;
}
