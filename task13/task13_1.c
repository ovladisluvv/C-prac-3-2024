#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <errno.h>

int
main(void)
{
    enum
    {
        GENERATIONS = 4,
        START_YEAR = 1900
    };
    errno = 0;

    int fd[2];
    if (pipe(fd) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == -1 || errno) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid1) {
        pid_t pid2 = fork();
        if (pid2 == -1 || errno) {
            fprintf(stderr, "fork error\n");
            exit(1);
        } else if (!pid2) {
            pid_t pid3 = fork();
            if (pid3 == -1 || errno) {
                fprintf(stderr, "fork error\n");
                exit(1);
            } else if (!pid3) {
                close(fd[0]);

                time_t cur_time = time(NULL);
                if (cur_time == -1 || errno) {
                    fprintf(stderr, "time error\n");
                    exit(1);
                }

                for (int i = 1; i < GENERATIONS; ++i) {
                    if (write(fd[1], &cur_time, sizeof(cur_time)) != sizeof(cur_time) || errno) {
                        fprintf(stderr, "write error\n");
                        exit(1);
                    }
                }

                close(fd[1]);
            } else {
                close(fd[1]);
                wait(NULL);

                time_t cur_time_sec = 0;
                if (read(fd[0], &cur_time_sec, sizeof(cur_time_sec)) != sizeof(cur_time_sec) || errno) {
                    fprintf(stderr, "read error\n");
                    exit(1);
                }

                close(fd[0]);

                struct tm cur_time;
                if (localtime_r(&cur_time_sec, &cur_time) == NULL || errno) {
                    fprintf(stderr, "localtime_r error\n");
                    exit(1);
                }

                printf("D:%02d\n", cur_time.tm_mday);
            }
        } else {
            close(fd[1]);
            wait(NULL);

            time_t cur_time_sec;
            if (read(fd[0], &cur_time_sec, sizeof(cur_time_sec)) != sizeof(cur_time_sec) || errno) {
                fprintf(stderr, "read error\n");
                exit(1);
            }

            close(fd[0]);

            struct tm cur_time;
            if (localtime_r(&cur_time_sec, &cur_time) == NULL || errno) {
                fprintf(stderr, "localtime_r error\n");
                exit(1);
            }

            printf("M:%02d\n", cur_time.tm_mon + 1);
        }
    } else {
        close(fd[1]);
        wait(NULL);

        time_t cur_time_sec;
        if (read(fd[0], &cur_time_sec, sizeof(cur_time_sec)) != sizeof(cur_time_sec) || errno) {
            fprintf(stderr, "read error\n");
            exit(1);
        }

        close(fd[0]);

        struct tm cur_time;
        if (localtime_r(&cur_time_sec, &cur_time) == NULL || errno) {
            fprintf(stderr, "localtime_r error\n");
            exit(1);
        }

        printf("Y:%4d\n", cur_time.tm_year + START_YEAR);
    }

    return 0;
}
