#ifndef MY_STRING_H
#define MY_STRING_H

#include <stddef.h>

void *my_memcpy_bytes(void *restrict dst, const void *restrict src, size_t n);
void *my_memcpy(void *restrict dst, const void *restrict src, size_t n);
size_t my_strlen_bytes(const char *s);
size_t my_strlen(const char *s);

#endif
