#include <stdint.h>
#include "my_string.h"

/* A word that is allowed to alias other types (GNU extension) */
typedef uintptr_t __attribute__((__may_alias__)) word_t;

#define WORD_SIZE sizeof(word_t)
#define ONES (UINTPTR_MAX / 0xFF)   /* 0x0101...01 */
#define HIGHS (ONES * 0x80)         /* 0x8080...80 */

void *my_memcpy_bytes(void *restrict dst, const void *restrict src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;

    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dst;
}

void *my_memcpy(void *restrict dst, const void *restrict src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;

    while (n > 0 && (uintptr_t)d % WORD_SIZE != 0) {
        *d++ = *s++;
        n--;
    }
    if ((uintptr_t)s % WORD_SIZE == 0) {
        while (n >= WORD_SIZE) {
            *(word_t *)d = *(const word_t *)s;
            d += WORD_SIZE;
            s += WORD_SIZE;
            n -= WORD_SIZE;
        }
    }
    while (n > 0) {
        *d++ = *s++;
        n--;
    }
    return dst;
}

size_t my_strlen_bytes(const char *s)
{
    size_t len = 0;

    while (s[len] != '\0') {
        len++;
    }
    return len;
}

/* Aligned word reads may go past the terminator, so ASan is off here */
__attribute__((no_sanitize_address))
size_t my_strlen(const char *s)
{
    const char *p = s;

    while ((uintptr_t)p % WORD_SIZE != 0) {
        if (*p == '\0') {
            return (size_t)(p - s);
        }
        p++;
    }

    const word_t *w = (const word_t *)p;
    while (((*w - ONES) & ~*w & HIGHS) == 0) {
        w++;
    }

    p = (const char *)w;
    while (*p != '\0') {
        p++;
    }
    return (size_t)(p - s);
}
