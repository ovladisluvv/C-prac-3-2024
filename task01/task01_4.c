#include <stdio.h>
#include <stdlib.h>

int
compare(const void *num1, const void *num2)
{
    int arg1 = *(const int *) num1, arg2 = *(const int *) num2;
    if ((arg1 ^ arg2) & 1) {
        return ((arg1 & 1) > (arg2 & 1)) - ((arg1 & 1) < (arg2 & 1));
    } else {
        if (arg1 & 1) {
            return (arg1 < arg2) - (arg1 > arg2);
        } else {
            return (arg1 > arg2) - (arg1 < arg2);
        }
    }
}

void
sort_even_odd(size_t count, int *data)
{
    qsort(data, count, sizeof(data[0]), compare);
}
