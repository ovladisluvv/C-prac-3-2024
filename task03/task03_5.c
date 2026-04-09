#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>
#include <errno.h>

enum
{
    BASE = 10,
    MAX_INT_LEN = 12
};

struct Elem
{
    struct Elem *next;
    char *str;
};

struct Elem *
create_node(struct Elem *next_node, char *data)
{
    struct Elem *node = calloc(1, sizeof(*node));
    node->next = next_node;
    node->str = data;
    return node;
}

struct Elem *
dup_elem(struct Elem *head)
{

    if (head == NULL) {
        return head;
    }
    struct Elem *to_ret = head;
    char *end_str;
    long long num;
    char flag = 1;
    errno = 0;

    num = strtoll(head->str, &end_str, BASE);
    if (*end_str || errno || end_str == head->str || (int) num != num || num == INT_MAX) {
        flag = 0;
    }
    if (flag) {
        char *num_str = strdup(head->str);
        snprintf(num_str, MAX_INT_LEN * sizeof(*num_str), "%lld", num + 1);
        struct Elem *new_head = create_node(head, num_str);
        to_ret = new_head;
    }

    while (head != NULL && head->next != NULL) {
        struct Elem *prev_head = head;
        head = head->next;
        flag = 1;
        errno = 0;
        num = strtoll(head->str, &end_str, BASE);
        if (*end_str || errno || end_str == head->str || (int) num != num || num == INT_MAX) {
            flag = 0;
        }
        if (flag) {
            char *num_str = strdup(head->str);
            snprintf(num_str, MAX_INT_LEN * sizeof(*num_str), "%lld", num + 1);
            struct Elem *temp_node = create_node(head, num_str);
            prev_head->next = temp_node;
        }
    }

    return to_ret;
}
