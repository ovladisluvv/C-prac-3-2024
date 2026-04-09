#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10
    };
    errno = 0;

    int count = strtol(argv[1], NULL, BASE);
    int semid = semget(IPC_PRIVATE, count, IPC_CREAT | 0666);

    unsigned short *sem_arg = calloc(count, sizeof(*sem_arg));
    semctl(semid, 0, SETALL, sem_arg);

    struct sembuf *p_arr = calloc(count, sizeof(*p_arr));
    struct sembuf *v_arr = calloc(count, sizeof(*v_arr));
    for (int i = 0; i < count; ++i) {
        v_arr[i].sem_num = i;
        v_arr[i].sem_op = 1;
        p_arr[i].sem_num = i;
        p_arr[i].sem_op = -1;
    }
    semop(semid, &v_arr[0], 1);

    pid_t *pid_arr = calloc(count, sizeof(*pid_arr));

    for (int i = 0; i < count; ++i) {
        pid_arr[i] = fork();
        if (pid_arr[i] == -1) {
            semctl(semid, 0, IPC_RMID);
            free(sem_arg);
            free(p_arr);
            free(v_arr);
            free(pid_arr);
            exit(1);
        } else if (!pid_arr[i]) {
            errno = 0;
            setbuf(stdin, NULL);
            for (;;) {
                semop(semid, &p_arr[i], 1);

                int cur_num;
                if (scanf("%d", &cur_num) != 1) {
                    semctl(semid, 0, IPC_RMID);
                    free(sem_arg);
                    free(p_arr);
                    free(v_arr);
                    free(pid_arr);
                    exit(0);
                }

                printf("%d %d\n", i, cur_num);
                fflush(stdout);

                int next = (((cur_num % count) + count) % count);
                semop(semid, &v_arr[next], 1);
            }
        }
    }

    wait(NULL);
    for (int i = 0; i < count; ++i) {
        kill(pid_arr[i], SIGKILL);
    }
    while (wait(NULL) != -1)
        ;

    free(sem_arg);
    free(p_arr);
    free(v_arr);
    free(pid_arr);
    semctl(semid, 0, IPC_RMID);

    return 0;
}
