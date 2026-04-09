#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

int
main(void)
{
    enum
    {
        CLEANING_CHECK = 3,
        THURSDAY_FROM_SUNDAY = 4,
        START_YEAR = 1900,
        DAYS_IN_WEEK = 7
    };
    int cur_year;
    scanf("%d", &cur_year);
    struct tm r;
    memset(&r, 0, sizeof(r));
    r.tm_isdst = -1;
    r.tm_year = cur_year - START_YEAR;
    r.tm_mday = 1;
    errno = 0;
    if (mktime(&r) == -1 || errno) {
        fprintf(stderr, "mktime error\n");
        exit(1);
    }

    while (r.tm_wday != THURSDAY_FROM_SUNDAY) {
        ++r.tm_yday;
        ++r.tm_wday;
        ++r.tm_mday;
        if (mktime(&r) == -1 || errno) {
            fprintf(stderr, "mktime error\n");
            exit(1);
        }
    }

    int thursdays_count = 1;
    while (r.tm_year == cur_year - START_YEAR) {
        if (!(thursdays_count % 2) && r.tm_mday % CLEANING_CHECK) {
            printf("%d %d\n", r.tm_mon + 1, r.tm_mday);
        }
        int cur_month = r.tm_mon;
        r.tm_yday += DAYS_IN_WEEK;
        r.tm_wday += DAYS_IN_WEEK;
        r.tm_mday += DAYS_IN_WEEK;
        if (mktime(&r) == -1 || errno) {
            fprintf(stderr, "mktime error\n");
            exit(1);
        }
        if (r.tm_mon == cur_month) {
            ++thursdays_count;
        } else {
            thursdays_count = 1;
        }
    }

    return 0;
}
