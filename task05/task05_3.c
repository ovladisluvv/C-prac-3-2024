#include <stdio.h>

const char MASK[] = "rwxrwxrwx";

int
parse_rwx_permissions(const char *str)
{
    if (str == NULL) {
        return -1;
    }

    enum
    {
        RIGHT_NUM_SIZE = sizeof(MASK) - 1
    };

    if (str[RIGHT_NUM_SIZE] != '\0') {
        return -1;
    }

    int ans = 0;

    for (int i = 0; i < RIGHT_NUM_SIZE; ++i) {
        if (str[i] == MASK[i]) {
            ans += 1 << (RIGHT_NUM_SIZE - 1 - i);
        } else if (str[i] != '-') {
            return -1;
        }
    }

    return ans;
}
