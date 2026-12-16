#include "dot.h"

#ifdef DOT_HAVE_AVX2
#include <immintrin.h>
#endif

float dot_scalar(const float *a, const float *b, size_t n)
{
    float sum = 0.0f;
    for (size_t i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

#ifdef DOT_HAVE_AVX2
__attribute__((target("avx2")))
float dot_avx2(const float *a, const float *b, size_t n)
{
    __m256 acc = _mm256_setzero_ps();
    size_t i = 0;

    for (; i + 8 <= n; i += 8) {
        __m256 va = _mm256_loadu_ps(a + i);
        __m256 vb = _mm256_loadu_ps(b + i);
        acc = _mm256_add_ps(acc, _mm256_mul_ps(va, vb));
    }

    float lanes[8];
    _mm256_storeu_ps(lanes, acc);

    float sum = 0.0f;
    for (int k = 0; k < 8; k++) {
        sum += lanes[k];
    }
    for (; i < n; i++) {
        sum += a[i] * b[i];
    }
    return sum;
}
#endif

int dot_avx2_available(void)
{
#ifdef DOT_HAVE_AVX2
    __builtin_cpu_init();
    return __builtin_cpu_supports("avx2") != 0;
#else
    return 0;
#endif
}

const char *dot_impl_name(void)
{
    return dot_avx2_available() ? "avx2" : "scalar";
}

float dot(const float *a, const float *b, size_t n)
{
#ifdef DOT_HAVE_AVX2
    if (dot_avx2_available()) {
        return dot_avx2(a, b, n);
    }
#endif
    return dot_scalar(a, b, n);
}
