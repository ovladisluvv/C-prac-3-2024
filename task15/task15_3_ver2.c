#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <pthread.h>
#include <errno.h>

int count, next = 0;
char end_flag = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *
pthread_func(void *arg)
{
    int proc_num = *(int *) arg;

    for (;;) {
        pthread_mutex_lock(&mutex);

        if (end_flag) {
            pthread_mutex_unlock(&mutex);
            break;
        }

        if (proc_num == next) {
            int cur_num;

            if (scanf("%d", &cur_num) != 1) {
                end_flag = 1;
                pthread_mutex_unlock(&mutex);
                break;
            }

            printf("%d %d\n", proc_num, cur_num);
            fflush(stdout);
            next = ((cur_num % count) + count) % count;
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10
    };
    errno = 0;

    count = strtol(argv[1], NULL, BASE);
    if (errno) {
        fprintf(stderr, "strtol error\n");
        exit(1);
    }

    pthread_t *pthread_arr = calloc(count, sizeof(*pthread_arr));
    int *proc_num_arr = calloc(count, sizeof(*proc_num_arr));

    for (int i = 0; i < count; ++i) {
        proc_num_arr[i] = i;
        if (pthread_create(&pthread_arr[i], NULL, pthread_func, &proc_num_arr[i]) != 0 || errno) {
            fprintf(stderr, "pthread_create error\n");
            exit(1);
        }
    }

    for (int i = 0; i < count; i++) {
        pthread_join(pthread_arr[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    free(pthread_arr);
    free(proc_num_arr);

    return 0;
}
