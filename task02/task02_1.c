#include <stdio.h>

int
main(void)
{
    enum
    {
        ARRAY_SIZE = 129,
        STRING_COUNT = 3
    };
    char cur_str[ARRAY_SIZE];
    char *to_print_array[4] = {"[Host:", ",Login:", ",Password:", "]"};
    for (int i = 0; i < STRING_COUNT; ++i) {
        if (fscanf(stdin, "%s", cur_str) != EOF) {
            printf("%s%s", to_print_array[i], cur_str);
        }
    }
    printf("%s\n", to_print_array[3]);
    return 0;
}
