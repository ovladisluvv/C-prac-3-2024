#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

int
main(void)
{
    const char OVERFLOW_OUTPUT[] = "18446744073709551616";
    enum
    {
        BASE = 2,
    };
    long long ans_num = 0;
    int cur_char;
    unsigned char to_print_flag = 0;

    while ((cur_char = getchar()) != EOF) {
        if ((cur_char == '1') || (cur_char == '0') || (cur_char == 'a')) {
            to_print_flag = 1;
            long long temp_num = ans_num;
            if (__builtin_smulll_overflow(ans_num, BASE, &ans_num) ||
                (cur_char == '0' && __builtin_saddll_overflow(ans_num, temp_num, &ans_num)) ||
                (cur_char == '1' && __builtin_saddll_overflow(ans_num, temp_num + 1, &ans_num)) ||
                (cur_char == 'a' && __builtin_saddll_overflow(ans_num, temp_num - 1, &ans_num))) {
                ans_num = 0;
                puts(OVERFLOW_OUTPUT);
                to_print_flag = 0;
                while (!isspace(getchar()))
                    ;
            }
        } else if (isspace(cur_char)) {
            if (to_print_flag) {
                printf("%lld\n", ans_num);
            }
            to_print_flag = 0;
            ans_num = 0;
        } else {
            fprintf(stderr, "wrong input\n");
            exit(1);
        }
    }
    if (to_print_flag) {
        printf("%lld\n", ans_num);
    }

    return 0;
}
