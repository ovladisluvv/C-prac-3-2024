#include <stdlib.h>
#include <string.h>

int
find_min(int num1, int num2)
{
    return num1 < num2 ? num1 : num2;
}

int
normalize_path(char *buf)
{
    int read_pos = 0, write_pos = 0;
    int len = strlen(buf);

    if (len > 1 && buf[len - 1] == '/') {
        buf[len - 1] = '\0';
    }

    while (buf[read_pos]) {
        if (buf[read_pos] == '/') {
            if (!write_pos || buf[write_pos - 1] != '/') {
                buf[write_pos++] = '/';
            }
            ++read_pos;
            continue;
        }

        int start = read_pos;
        int comp_len = 0;

        while (buf[read_pos] != '/' && buf[read_pos]) {
            ++comp_len;
            ++read_pos;
        }

        if (comp_len == 1 && buf[start] == '.') {
            continue;
        } else if (comp_len == 2 && buf[start] == '.' && buf[start + 1] == '.') {
            if (write_pos > 1) {
                --write_pos;
                while (write_pos > 0 && buf[write_pos - 1] != '/') {
                    --write_pos;
                }
            }
            continue;
        }

        while (start < read_pos) {
            buf[write_pos++] = buf[start++];
        }
    }

    if (write_pos > 1 && buf[write_pos - 1] == '/') {
        --write_pos;
    }

    buf[write_pos] = '\0';
    return write_pos;
}

char *
relativize_path(const char *path1, const char *path2)
{
    char *str1 = strdup(path1);
    char *str2 = strdup(path2);
    int len1 = normalize_path(str1);
    int len2 = normalize_path(str2);
    char *ans_str = calloc((len1 + len2) * 3, sizeof(*ans_str));
    int pref_count = 0, slash_pos = 0;
    int min_len = find_min(len1, len2);

    while (pref_count < min_len && str1[pref_count] == str2[pref_count]) {
        if (str1[pref_count] == '/') {
            slash_pos = pref_count;
        }
        ++pref_count;
    }

    if (pref_count == len2 && pref_count != len1) {
        slash_pos = len2;
    }

    int cur_ind = slash_pos + 1;
    int ans_len = 0;

    while (cur_ind < len1) {
        if (str1[cur_ind] == '/') {
            if (ans_len) {
                ans_str[ans_len++] = '/';
            }
            ans_str[ans_len++] = '.';
            ans_str[ans_len++] = '.';
        }
        ++cur_ind;
    }

    if (!ans_len) {
        ++slash_pos;
    }
    if (slash_pos < len2 + 1) {
        strcpy(ans_str + ans_len, str2 + slash_pos);
    }

    if (!ans_str[0]) {
        ans_str[0] = '.';
        ans_str[1] = '\0';
    }

    free(str1);
    free(str2);
    return ans_str;
}
