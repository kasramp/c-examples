#include <stdint.h>
#include <stdlib.h>
#include "intbuf.h"

struct int_buf *int_buf_create(size_t count)
{
    if (count > (SIZE_MAX - sizeof(struct int_buf)) / sizeof(int)) {
        return NULL;
    }

    struct int_buf *buf = calloc(1, sizeof(*buf) + count * sizeof(int));
    if (buf == NULL) {
        return NULL;
    }

    buf->count = count;
    return buf;
}

void int_buf_free(struct int_buf *buf)
{
    free(buf);
}

int int_buf_get(const struct int_buf *buf, size_t index, int *out)
{
    if (buf == NULL || out == NULL || index >= buf->count) {
        return -1;
    }

    *out = buf->items[index];
    return 0;
}

int int_buf_set(struct int_buf *buf, size_t index, int value)
{
    if (buf == NULL || index >= buf->count) {
        return -1;
    }

    buf->items[index] = value;
    return 0;
}

long int_buf_sum(const struct int_buf *buf)
{
    long sum = 0;

    for (size_t i = 0; i < buf->count; i++) {
        sum += buf->items[i];
    }
    return sum;
}
