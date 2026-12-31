#define _POSIX_C_SOURCE 200809L

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "my_string.h"

#define MAX_SIZE (1 << 20)
#define BYTES_PER_RUN (64 * 1024 * 1024)
#define RUNS 7

typedef void *(*memcpy_fn)(void *restrict, const void *restrict, size_t);
typedef size_t (*strlen_fn)(const char *);

static void use(uintptr_t value)
{
    __asm__ volatile("" : : "r"(value) : "memory");
}

static double now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

static double time_memcpy(memcpy_fn fn, char *dst, const char *src, size_t n)
{
    memcpy_fn volatile hidden = fn;
    size_t calls = BYTES_PER_RUN / n;
    double best = 0;

    for (int run = 0; run < RUNS; run++) {
        double start = now_ns();
        for (size_t i = 0; i < calls; i++) {
            hidden(dst, src, n);
            use((uintptr_t)dst);
        }
        double per_call = (now_ns() - start) / calls;
        if (run == 0 || per_call < best) {
            best = per_call;
        }
    }
    return best;
}

static double time_strlen(strlen_fn fn, const char *s, size_t n)
{
    strlen_fn volatile hidden = fn;
    size_t calls = BYTES_PER_RUN / n;
    double best = 0;

    for (int run = 0; run < RUNS; run++) {
        double start = now_ns();
        for (size_t i = 0; i < calls; i++) {
            use(hidden(s));
        }
        double per_call = (now_ns() - start) / calls;
        if (run == 0 || per_call < best) {
            best = per_call;
        }
    }
    return best;
}

int main(void)
{
    const size_t sizes[] = {8, 64, 512, 4096, 65536, MAX_SIZE};
    const size_t count = sizeof(sizes) / sizeof(sizes[0]);
    char *src = malloc(MAX_SIZE + 16);
    char *dst = malloc(MAX_SIZE + 16);

    if (src == NULL || dst == NULL) {
        free(src);
        free(dst);
        return 1;
    }
    memset(src, 'a', MAX_SIZE + 16);
    memset(dst, 0, MAX_SIZE + 16);

    puts("memcpy, ns per call");
    puts("    size offset      bytes      words       libc");
    for (size_t i = 0; i < count; i++) {
        for (size_t off = 0; off <= 1; off++) {
            size_t n = sizes[i];
            printf("%8zu %6zu %10.1f %10.1f %10.1f\n", n, off,
                   time_memcpy(my_memcpy_bytes, dst, src + off, n),
                   time_memcpy(my_memcpy, dst, src + off, n),
                   time_memcpy(memcpy, dst, src + off, n));
        }
    }

    puts("\nstrlen, ns per call");
    puts("    size offset      bytes      words       libc");
    for (size_t i = 0; i < count; i++) {
        for (size_t off = 0; off <= 1; off++) {
            size_t n = sizes[i];
            src[off + n] = '\0';
            printf("%8zu %6zu %10.1f %10.1f %10.1f\n", n, off,
                   time_strlen(my_strlen_bytes, src + off, n),
                   time_strlen(my_strlen, src + off, n),
                   time_strlen(strlen, src + off, n));
            src[off + n] = 'a';
        }
    }

    free(src);
    free(dst);
    return 0;
}
