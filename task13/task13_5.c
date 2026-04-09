#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

unsigned long long limit;

void
ping_pong_turn(int son_id, FILE *f1_in, FILE *f1_out, FILE *f2_in, FILE *f2_out)
{
    pid_t pid = fork();
    if (pid == -1) {
        fprintf(stderr, "fork error\n");
        exit(1);
    } else if (!pid) {
        fclose(f1_out);
        fclose(f2_in);

        unsigned long long cur_num;
        fscanf(f1_in, "%llu", &cur_num);

        while (cur_num < limit) {
            printf("%d %llu\n", son_id, cur_num);
            fflush(stdout);
            fprintf(f2_out, "%llu\n", ++cur_num);
            fflush(f2_out);
            fscanf(f1_in, "%llu", &cur_num);
        }

        fclose(f1_in);
        fclose(f2_out);
        exit(0);
    }
}

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10,
        FIRST_SON_ID = 1,
        SECOND_SON_ID = 2
    };
    errno = 0;
    limit = strtoull(argv[1], NULL, BASE);
    if (errno) {
        fprintf(stderr, "strtoull error\n");
        exit(1);
    }

    const char mode[2][2] = {"r", "w"};

    int fd1[2], fd2[2];
    pipe(fd1);
    if (pipe(fd1) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }
    pipe(fd2);
    if (pipe(fd2) == -1 || errno) {
        fprintf(stderr, "pipe error\n");
        exit(1);
    }

    FILE *f1[2], *f2[2];
    int max_iters = sizeof(fd1) / sizeof(*fd1);
    for (int i = 0; i < max_iters; ++i) {
        f1[i] = fdopen(fd1[i], mode[i]);
        if (f1[i] == NULL || errno) {
            fprintf(stderr, "fdopen error\n");
            exit(1);
        }

        f2[i] = fdopen(fd2[i], mode[i]);
        if (f2[i] == NULL || errno) {
            fclose(f1[0]);
            fclose(f1[1]);
            fprintf(stderr, "fdopen error\n");
            exit(1);
        }
    }

    ping_pong_turn(FIRST_SON_ID, f1[0], f1[1], f2[0], f2[1]);
    ping_pong_turn(SECOND_SON_ID, f2[0], f2[1], f1[0], f1[1]);

    fprintf(f1[1], "%d\n", 1);
    fclose(f1[0]);
    fclose(f1[1]);
    fclose(f2[1]);
    fclose(f2[0]);

    while (wait(NULL) != -1)
        ;

    printf("Done\n");
    return 0;
}
