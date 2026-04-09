#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    if (argc < 2) {
        printf("0\n");
        return 0;
    }

    int ans = 0, status;
    pid_t pid;

    errno = 0;
    for (int i = 1; i < argc; ++i) {
        if (argv[i][0] == 'p') {
            if (!(pid = fork())) {
                execlp(argv[i] + 1, argv[i] + 1, NULL);
                fprintf(stderr, "execlp error\n");
                exit(1);
            }
        } else if (argv[i][0] == 's') {
            int status;
            while (wait(&status) != -1) {
                if (WIFEXITED(status) && !WEXITSTATUS(status)) {
                    ++ans;
                }
            }
            if (!(pid = fork())) {
                execlp(argv[i] + 1, argv[i] + 1, NULL);
                fprintf(stderr, "execlp error\n");
                exit(1);
            } else {
                wait(&status);
                if (WIFEXITED(status) && !WEXITSTATUS(status)) {
                    ++ans;
                }
            }
        }
    }

    while (wait(&status) != -1) {
        if (WIFEXITED(status) && !WEXITSTATUS(status)) {
            ++ans;
        }
    }

    printf("%d\n", ans);

    return 0;
}
