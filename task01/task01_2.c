#include <stdio.h>

int
main(void)
{
    enum
    {
        BIT_MASK1 = 0b111011,
        BIT_MASK2 = 0b001000,
        INDEX_OFFSET = 1
    };
    char SYM_ARR[] = "@0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ#";
    int cur_sym;
    char flag;

    while ((cur_sym = getchar()) != EOF) {
        flag = 0;
        if ('0' <= cur_sym && cur_sym <= '9') {
            cur_sym -= '0' - INDEX_OFFSET;
            flag = 1;
        } else if ('a' <= cur_sym && cur_sym <= 'z') {
            cur_sym -= 'a' - INDEX_OFFSET - ('9' - '0' + INDEX_OFFSET);
            flag = 1;
        } else if ('A' <= cur_sym && cur_sym <= 'Z') {
            cur_sym -= 'A' - INDEX_OFFSET - ('9' - '0' + INDEX_OFFSET) - ('z' - 'a' + INDEX_OFFSET);
            flag = 1;
        }
        if (flag) {
            cur_sym &= BIT_MASK1;
            cur_sym ^= BIT_MASK2;
            putchar(SYM_ARR[cur_sym]);
        }
    }

    return 0;
}
