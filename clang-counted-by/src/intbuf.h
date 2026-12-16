#ifndef INTBUF_H
#define INTBUF_H

#include <stddef.h>

#if defined(__has_attribute)
#if __has_attribute(counted_by)
#define COUNTED_BY(n) __attribute__((counted_by(n)))
#endif
#endif

#ifndef COUNTED_BY
#define COUNTED_BY(n)
#endif

struct int_buf {
    size_t count;
    int items[] COUNTED_BY(count);
};

struct int_buf *int_buf_create(size_t count);
void int_buf_free(struct int_buf *buf);
int int_buf_get(const struct int_buf *buf, size_t index, int *out);
int int_buf_set(struct int_buf *buf, size_t index, int value);
long int_buf_sum(const struct int_buf *buf);

#endif
