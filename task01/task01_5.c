#include <stdio.h>
#include <stdlib.h>

void
generate(int *arr, int count, int ind)
{
    char flag;
    if (!ind) {
        for (int i = 1; i <= count; ++i) {
            arr[ind] = i;
            generate(arr, count, ind + 1);
        }
    } else if (ind == count) {
        for (int i = 0; i < count; ++i) {
            printf("%d", arr[i]);
        }
        printf("\n");
    } else {
        for (int i = 1; i <= count; ++i) {
            flag = 1;
            for (int j = 0; j < ind; ++j) {
                if (i == arr[j]) {
                    flag = 0;
                    break;
                }
            }
            if (flag) {
                arr[ind] = i;
                generate(arr, count, ind + 1);
            }
        }
    }
}

int
main(void)
{
    enum
    {
        MIN_ALLOWED_N = 1,
        MAX_ALLOWED_N = 9
    };
    int n;
    if (scanf("%d", &n) != 1 || n < MIN_ALLOWED_N || n > MAX_ALLOWED_N) {
        exit(1);
    }
    int *num_arr = calloc(n, sizeof(*num_arr));
    generate(num_arr, n, 0);
    free(num_arr);
    return 0;
}
