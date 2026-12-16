#ifndef DOT_H
#define DOT_H

#include <stddef.h>

#if defined(__x86_64__) && defined(__GNUC__)
#define DOT_HAVE_AVX2 1
#endif

float dot_scalar(const float *a, const float *b, size_t n);

#ifdef DOT_HAVE_AVX2
float dot_avx2(const float *a, const float *b, size_t n);
#endif

int dot_avx2_available(void);
const char *dot_impl_name(void);
float dot(const float *a, const float *b, size_t n);

#endif
