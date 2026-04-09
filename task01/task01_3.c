#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void
print_table(int *table, int n)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n - 1; ++j) {
            printf("%d ", table[i * (n - 1) + j]);
        }
        printf("\n");
    }
}

int
main(void)
{
    enum
    {
        FIRST_PRIME_NUM = 2,
        MAX_ALLOWED_N = 1999
    };
    int n;
    if (scanf("%d", &n) != 1 || n < FIRST_PRIME_NUM || n > MAX_ALLOWED_N) {
        exit(1);
    }
    for (int i = FIRST_PRIME_NUM; i < (int) sqrt(n) + 1; ++i) {
        if (!(n % i)) {
            exit(1);
        }
    }
    int *div_table = calloc(n * (n - 1), sizeof(*div_table));
    if (div_table == NULL) {
        exit(1);
    }

    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < n - 1; ++j) {
            div_table[(i * (j + 1) % n) * (n - 1) + j] = i;
        }
    }

    print_table(div_table, n);
    free(div_table);

    return 0;
}
