#include <stdlib.h>
#include <string.h>
#include "wire.h"

static bool write_bytes(struct writer *w, const void *src, size_t n)
{
    if (n > w->cap - w->len) {
        return false;
    }
    memcpy(w->data + w->len, src, n);
    w->len += n;
    return true;
}

static const uint8_t *read_bytes(struct reader *r, size_t n)
{
    if (n > r->len - r->pos) {
        return NULL;
    }
    const uint8_t *p = r->data + r->pos;
    r->pos += n;
    return p;
}

static bool put_le(struct writer *w, uint32_t value, size_t n)
{
    uint8_t bytes[4];
    for (size_t i = 0; i < n; i++) {
        bytes[i] = (uint8_t)(value >> (8 * i));
    }
    return write_bytes(w, bytes, n);
}

static bool get_le(struct reader *r, uint32_t *value, size_t n)
{
    const uint8_t *p = read_bytes(r, n);
    if (p == NULL) {
        return false;
    }
    *value = 0;
    for (size_t i = 0; i < n; i++) {
        *value |= (uint32_t)p[i] << (8 * i);
    }
    return true;
}

bool put_U8(struct writer *w, const uint8_t *v)
{
    return put_le(w, *v, 1);
}

bool put_U32(struct writer *w, const uint32_t *v)
{
    return put_le(w, *v, 4);
}

bool put_I32(struct writer *w, const int32_t *v)
{
    return put_le(w, (uint32_t)*v, 4);
}

bool put_STR(struct writer *w, char *const *v)
{
    if (*v == NULL) {
        return false;
    }
    size_t n = strlen(*v);
    if (n > UINT16_MAX) {
        return false;
    }
    return put_le(w, (uint32_t)n, 2) && write_bytes(w, *v, n);
}

bool get_U8(struct reader *r, uint8_t *v)
{
    uint32_t raw;
    if (!get_le(r, &raw, 1)) {
        return false;
    }
    *v = (uint8_t)raw;
    return true;
}

bool get_U32(struct reader *r, uint32_t *v)
{
    return get_le(r, v, 4);
}

bool get_I32(struct reader *r, int32_t *v)
{
    uint32_t raw;
    if (!get_le(r, &raw, 4)) {
        return false;
    }
    memcpy(v, &raw, sizeof(*v));
    return true;
}

bool get_STR(struct reader *r, char **v)
{
    uint32_t n;
    if (!get_le(r, &n, 2)) {
        return false;
    }
    const uint8_t *p = read_bytes(r, n);
    if (p == NULL || memchr(p, '\0', n) != NULL) {
        return false;
    }
    char *s = malloc((size_t)n + 1);
    if (s == NULL) {
        return false;
    }
    memcpy(s, p, n);
    s[n] = '\0';
    *v = s;
    return true;
}

void drop_U8(uint8_t *v)
{
    (void)v;
}

void drop_U32(uint32_t *v)
{
    (void)v;
}

void drop_I32(int32_t *v)
{
    (void)v;
}

void drop_STR(char **v)
{
    free(*v);
    *v = NULL;
}
