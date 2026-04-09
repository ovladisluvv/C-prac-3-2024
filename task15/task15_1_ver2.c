#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <pthread.h>
#include <errno.h>

int nproc, maxval, val = 0;
unsigned long long cur_proc = 1, prev = 0;
char end_flag = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *
pthread_func(void *arg)
{
    int proc_num = *(int *) arg;

    for (;;) {
        pthread_mutex_lock(&mutex);

        while (proc_num != cur_proc && !end_flag) {
            pthread_cond_wait(&cond, &mutex);
        }

        if (end_flag) {
            pthread_mutex_unlock(&mutex);
            break;
        }

        printf("%d %d %llu\n", proc_num, val, prev);
        fflush(stdout);
        ++val;

        if (val > maxval) {
            end_flag = 1;
            pthread_cond_broadcast(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        prev = proc_num;
        cur_proc = val % nproc;
        cur_proc = (cur_proc * cur_proc) % nproc;
        cur_proc = (cur_proc * cur_proc) % nproc;
        ++cur_proc;

        pthread_cond_broadcast(&cond);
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

    nproc = strtol(argv[1], NULL, BASE);
    if (errno) {
        fprintf(stderr, "strtol error\n");
        exit(1);
    }

    maxval = strtol(argv[3], NULL, BASE);
    if (errno) {
        fprintf(stderr, "strtol error\n");
        exit(1);
    }

    pthread_t *pthread_arr = calloc(nproc, sizeof(*pthread_arr));
    int *proc_num_arr = calloc(nproc, sizeof(*proc_num_arr));

    for (int i = 0; i < nproc; ++i) {
        proc_num_arr[i] = i + 1;
        if (pthread_create(&pthread_arr[i], NULL, pthread_func, &proc_num_arr[i]) != 0 || errno) {
            fprintf(stderr, "pthread_create error\n");
            exit(1);
        }
    }

    for (int i = 0; i < nproc; ++i) {
        pthread_join(pthread_arr[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    free(pthread_arr);
    free(proc_num_arr);

    return EXIT_SUCCESS;
}
