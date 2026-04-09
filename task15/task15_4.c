#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

typedef struct
{
    long type;
    long long value1;
    long long value2;
} msgbuf;

void
proc(int num, int n, int msgid, long long maxval)
{
    for (;;) {
        msgbuf msg;
        if (msgrcv(msgid, &msg, sizeof(msg), num + 1, 0) == -1) {
            if (errno == EIDRM) {
                exit(0);
            }
            exit(1);
        }
        if (msg.value2 > maxval) {
            msgctl(msgid, IPC_RMID, NULL);
            exit(0);
        }
        long long ans = msg.value1 + msg.value2;
        printf("%d %lld\n", num, ans);
        fflush(stdout);

        int next = ans % n;
        msg.type = next + 1;
        msg.value1 = msg.value2;
        msg.value2 = ans;

        if (msgsnd(msgid, &msg, sizeof(msg), 0) == -1) {
            if (errno == EIDRM) {
                exit(0);
            }
            exit(1);
        }
    }
}

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 10
    };
    errno = 0;

    key_t key = strtol(argv[1], NULL, BASE);
    int n = strtol(argv[2], NULL, BASE);
    long long value1 = strtoll(argv[3], NULL, BASE);
    long long value2 = strtoll(argv[4], NULL, BASE);
    long long maxval = strtoll(argv[5], NULL, BASE);

    int msgid = msgget(key, IPC_CREAT | 0666);

    for (int i = 0; i < n; ++i) {
        pid_t pid = fork();
        if (pid == -1 || errno) {
            msgctl(msgid, IPC_RMID, NULL);
            while (wait(NULL) != -1)
                ;
            exit(1);
        } else if (!pid) {
            errno = 0;
            proc(i, n, msgid, maxval);
        }
    }

    msgbuf msg;
    msg.type = 1;
    msg.value1 = value1;
    msg.value2 = value2;
    msgsnd(msgid, &msg, sizeof(msg), 0);

    while (wait(NULL) != -1)
        ;

    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}
