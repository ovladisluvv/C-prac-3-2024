#include <string.h>

struct s1
{
    char f1;
    long long f2;
    char f3;
};

struct s2
{
    long long f2;
    char f1;
    char f3;
};

size_t
compactify(void *ptr, size_t size)
{
    if (!size) {
        return 0;
    }

    struct s1 *s1_arr = (struct s1 *) ptr;
    struct s2 *s2_arr = (struct s2 *) ptr;
    int struct_count = size / sizeof(*s1_arr);

    for (int i = 0; i < struct_count; ++i) {
        struct s1 temp = *s1_arr;
        s2_arr->f1 = temp.f1;
        s2_arr->f2 = temp.f2;
        s2_arr->f3 = temp.f3;
        ++s1_arr;
        ++s2_arr;
    }

    return struct_count * sizeof(*s2_arr);
}
