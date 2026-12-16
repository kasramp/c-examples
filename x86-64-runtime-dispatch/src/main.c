#include <stdio.h>
#include "dot.h"

#define N 1000

int main(void)
{
    float a[N];
    float b[N];

    for (size_t i = 0; i < N; i++) {
        a[i] = (float)(i % 10);
        b[i] = 1.0f;
    }

    printf("implementation: %s\n", dot_impl_name());
    printf("dot = %.1f\n", dot(a, b, N));
    return 0;
}
