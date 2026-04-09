#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <errno.h>

int nproc;
pid_t *pid_arr;

void
handler(int sig)
{
    for (int i = 0; i < nproc; ++i) {
        if (pid_arr[i]) {
            kill(pid_arr[i], SIGKILL);
        }
    }
}

int
main(int argc, char **argv)
{
    sigaction(SIGUSR1, &(struct sigaction){.sa_handler = handler, .sa_flags = SA_RESTART}, NULL);

    enum
    {
        BASE = 10
    };
    errno = 0;

    nproc = strtol(argv[1], NULL, BASE);
    unsigned maxval = strtoul(argv[3], NULL, BASE);

    pid_arr = calloc(nproc, sizeof(*pid_arr));
    unsigned short *sem_arg = calloc(nproc, sizeof(*sem_arg));
    struct sembuf *p_arr = calloc(nproc, sizeof(*p_arr));
    struct sembuf *v_arr = calloc(nproc, sizeof(*v_arr));

    int semid = semget(IPC_PRIVATE, nproc, IPC_CREAT | 0666);
    if (semid == -1 || errno) {
        exit(1);
    }

    if (semctl(semid, 0, SETALL, sem_arg) == -1 || errno) {
        exit(1);
    }

    int shmid1 = shmget(IPC_PRIVATE, sizeof(maxval), IPC_CREAT | 0666);
    if (shmid1 == -1 || errno) {
        exit(1);
    }

    unsigned *val = shmat(shmid1, NULL, 0);
    if (*val == -1 || errno) {
        exit(1);
    }

    val[0] = 0;

    int shmid2 = shmget(IPC_PRIVATE, sizeof(maxval), IPC_CREAT | 0666);
    if (shmid2 == -1 || errno) {
        exit(1);
    }

    int *sender = shmat(shmid2, NULL, 0);
    if (*sender == -1 || errno) {
        exit(1);
    }

    sender[0] = 0;

    for (int i = 0; i < nproc; ++i) {
        v_arr[i].sem_num = i;
        v_arr[i].sem_op = 1;
        p_arr[i].sem_num = i;
        p_arr[i].sem_op = -1;
    }

    if (semop(semid, &v_arr[0], 1) == -1 || errno) {
        exit(1);
    }

    for (int i = 0; i < nproc; ++i) {
        pid_arr[i] = fork();
        if (pid_arr[i] == -1) {
            exit(1);
        } else if (!pid_arr[i]) {
            errno = 0;
            if (semget(IPC_PRIVATE, nproc, 0) == -1 || errno) {
                exit(1);
            }
            for (;;) {
                if (semop(semid, &p_arr[i], 1) == -1 || errno) {
                    exit(1);
                }

                printf("%d %u %d\n", i + 1, *val, *sender);
                fflush(stdout);

                ++(*val);
                if (*val > maxval) {
                    kill(getppid(), SIGUSR1);
                    exit(0);
                }

                unsigned long long next = (*val) % nproc;
                next = (next * next) % nproc;
                next = (next * next) % nproc;
                *sender = i + 1;

                if (semop(semid, &v_arr[next], 1) == -1 || errno) {
                    exit(1);
                }
            }
        }
    }

    while (wait(NULL) != -1)
        ;

    semctl(semid, IPC_RMID, 0);
    shmdt(val);
    shmctl(shmid1, IPC_RMID, 0);
    shmdt(sender);
    shmctl(shmid2, IPC_RMID, 0);
    free(sem_arg);
    free(pid_arr);
    free(p_arr);
    free(v_arr);

    return 0;
}
