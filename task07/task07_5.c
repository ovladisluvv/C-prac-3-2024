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
        MONDAY_FROM_SUNDAY = 1,
        START_YEAR = 1900,
        DAYS_IN_WEEK = 7,
        KNOWN_FULL_MOON_YEAR = 2021 - START_YEAR,
        KNOWN_FULL_MOON_MONTH = 4,
        KNOWN_FULL_MOON_DAY = 26,
        KNOWN_FULL_MOON_HOUR = 10,
        KNOWN_FULL_MOON_MINUTE = 13,
        FULL_MOON_INTERVAL_DAYS = 29,
        FULL_MOON_INTERVAL_HOURS = 12,
        FULL_MOON_INTERVAL_MINUTES = 44,
        DAYS_TO_EVENT_ALLOWANCE = 255,
        MONDAYS_TO_EVENT_ALLOWANCE = 4
    };
    int cur_year;
    scanf("%d", &cur_year);
    cur_year -= START_YEAR;

    struct tm r;
    memset(&r, 0, sizeof(r));
    r.tm_isdst = -1;
    r.tm_year = KNOWN_FULL_MOON_YEAR;
    r.tm_mon = KNOWN_FULL_MOON_MONTH;
    r.tm_mday = KNOWN_FULL_MOON_DAY;
    r.tm_hour = KNOWN_FULL_MOON_HOUR;
    r.tm_min = KNOWN_FULL_MOON_MINUTE;
    errno = 0;
    if (mktime(&r) == -1 || errno) {
        fprintf(stderr, "mktime error\n");
        exit(1);
    }

    if (cur_year > KNOWN_FULL_MOON_YEAR || (cur_year == KNOWN_FULL_MOON_YEAR && r.tm_yday <= DAYS_TO_EVENT_ALLOWANCE)) {
        while (r.tm_year != cur_year || r.tm_yday <= DAYS_TO_EVENT_ALLOWANCE) {
            r.tm_mday += FULL_MOON_INTERVAL_DAYS;
            r.tm_wday += FULL_MOON_INTERVAL_DAYS;
            r.tm_yday += FULL_MOON_INTERVAL_DAYS;
            r.tm_hour += FULL_MOON_INTERVAL_HOURS;
            r.tm_min += FULL_MOON_INTERVAL_MINUTES;

            if (mktime(&r) == -1 || errno) {
                fprintf(stderr, "mktime error\n");
                exit(1);
            }
        }
    } else if (cur_year < KNOWN_FULL_MOON_YEAR ||
               (cur_year == KNOWN_FULL_MOON_DAY && r.tm_yday > DAYS_TO_EVENT_ALLOWANCE)) {
        while (r.tm_year != cur_year || r.tm_yday > DAYS_TO_EVENT_ALLOWANCE) {
            r.tm_mday -= FULL_MOON_INTERVAL_DAYS;
            r.tm_wday -= FULL_MOON_INTERVAL_DAYS;
            r.tm_yday -= FULL_MOON_INTERVAL_DAYS;
            r.tm_hour -= FULL_MOON_INTERVAL_HOURS;
            r.tm_min -= FULL_MOON_INTERVAL_MINUTES;

            if (mktime(&r) == -1 || errno) {
                fprintf(stderr, "mktime error\n");
                exit(1);
            }
        }

        r.tm_mday += FULL_MOON_INTERVAL_DAYS;
        r.tm_wday += FULL_MOON_INTERVAL_DAYS;
        r.tm_yday += FULL_MOON_INTERVAL_DAYS;
        r.tm_hour += FULL_MOON_INTERVAL_HOURS;
        r.tm_min += FULL_MOON_INTERVAL_MINUTES;

        if (mktime(&r) == -1 || errno) {
            fprintf(stderr, "mktime error\n");
            exit(1);
        }
    }

    ++r.tm_mday;
    ++r.tm_wday;
    ++r.tm_yday;

    if (mktime(&r) == -1 || errno) {
        fprintf(stderr, "mktime error\n");
        exit(1);
    }

    while (r.tm_wday != MONDAY_FROM_SUNDAY) {
        ++r.tm_wday;
        ++r.tm_mday;
        ++r.tm_yday;

        if (mktime(&r) == -1 || errno) {
            fprintf(stderr, "mktime error\n");
            exit(1);
        }
    }

    for (int mondays = 1; mondays < 4; ++mondays) {
        r.tm_wday += DAYS_IN_WEEK;
        r.tm_mday += DAYS_IN_WEEK;
        r.tm_yday += DAYS_IN_WEEK;
        
        if (mktime(&r) == -1 || errno) {
            fprintf(stderr, "mktime error\n");
            exit(1);
        }
    }

    printf("%d-%02d-%02d\n", r.tm_year + START_YEAR, r.tm_mon + 1, r.tm_mday);

    return 0;
}
