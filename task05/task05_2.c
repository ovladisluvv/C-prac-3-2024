#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
main(int argc, char **argv)
{
    enum
    {
        BASE = 8,
    };

    for (int i = 1; i < argc; ++i) {
        char ans[] = "rwxrwxrwx";
        long ans_len = sizeof(ans) - 1;
        char *check;
        int cur_num = strtol(argv[i], &check, BASE);
        for (int j = 0; j < ans_len; ++j) {
            if (!(cur_num & (1 << (ans_len - 1 - j)))) {
                ans[j] = '-';
            }
        }
        puts(ans);
    }

    return 0;
}
