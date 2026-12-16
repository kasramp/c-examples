#include <stdio.h>
#include <string.h>
#include "intbuf.h"

int main(int argc, char *argv[])
{
    struct int_buf *buf = int_buf_create(4);
    if (buf == NULL) {
        return 1;
    }

    for (size_t i = 0; i < buf->count; i++) {
        int_buf_set(buf, i, (int)i * 10);
    }
    printf("sum = %ld\n", int_buf_sum(buf));

    if (argc > 1 && strcmp(argv[1], "oob") == 0) {
        size_t index = buf->count + (size_t)argc;
        printf("reading items[%zu]\n", index);
        printf("value = %d\n", buf->items[index]);
    }

    int_buf_free(buf);
    return 0;
}
