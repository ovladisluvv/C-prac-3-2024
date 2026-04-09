#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdint.h>
#include <errno.h>

struct Node
{
    int32_t key;
    int32_t left_idx;
    int32_t right_idx;
};

int
my_read(int fd, unsigned char *buf, int count)
{
    int total_read = 0, read_now = 0;
    while (total_read < count) {
        read_now = read(fd, buf + total_read, count - total_read);
        if (read_now < 0) {
            return -1;
        }
        total_read += read_now;
    }
    return total_read;
}

int
read_node(int fd, struct Node *node, int ind)
{
    unsigned char buf[sizeof(*node)];
    lseek(fd, ind * sizeof(*node), SEEK_SET);
    int bytes_read = my_read(fd, buf, sizeof(buf));

    if (bytes_read != sizeof(buf)) {
        fprintf(stderr, "read error\n");
        exit(1);
    }

    node->key = (buf[0] << 24) | (buf[1] << 16) | (buf[2] << 8) | buf[3];
    node->left_idx = (buf[4] << 24) | (buf[5] << 16) | (buf[6] << 8) | buf[7];
    node->right_idx = (buf[8] << 24) | (buf[9] << 16) | (buf[10] << 8) | buf[11];

    return 0;
}

void
print_keys(int fd, int ind)
{
    struct Node node;

    if (read_node(fd, &node, ind)) {
        return;
    }

    if (node.right_idx) {
        print_keys(fd, node.right_idx);
    }
    printf("%d\n", node.key);
    if (node.left_idx) {
        print_keys(fd, node.left_idx);
    }
}

int
main(int argc, char **argv)
{
    int fd = open(argv[1], O_RDONLY);
    struct stat val;
    errno = 0;
    if (fstat(fd, &val) < 0 || errno) {
        fprintf(stderr, "open error\n");
        exit(1);
    }
    print_keys(fd, 0);
    close(fd);
    return 0;
}
