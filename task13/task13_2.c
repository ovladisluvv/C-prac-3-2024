#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int
main(void)
{
    errno = 0;

    int fd[2];
    if (pipe(fd) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == -1) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid1) {
        pid_t pid2 = fork();
        if (pid2 == -1) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid2) {
            close(fd[1]);
            long long ans = 0;
            int cur_num;

            int check = read(fd[0], &cur_num, sizeof(cur_num));
            while (check > 0) {
                if (check != sizeof(cur_num) || errno) {
                    fprintf(stderr, "read error\n");
                    exit(1);
                }
                ans += cur_num;
                check = read(fd[0], &cur_num, sizeof(cur_num));
            }
            if (check == -1 || errno) {
                fprintf(stderr, "read error\n");
                exit(1);
            }

            close(fd[0]);
            printf("%lld\n", ans);
            exit(0);
        } else {
            close(fd[0]);
            close(fd[1]);
            wait(NULL);
        }
    } else {
        close(fd[0]);

        int cur_num;
        while (scanf("%d", &cur_num) != EOF) {
            if (write(fd[1], &cur_num, sizeof(cur_num)) != sizeof(cur_num) || errno) {
                fprintf(stderr, "write error\n");
                exit(1);
            }
        }

        close(fd[1]);
        wait(NULL);
    }

    return 0;
}
