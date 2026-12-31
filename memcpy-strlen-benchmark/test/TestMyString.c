#include <stdlib.h>
#include <string.h>
#include "unity.h"
#include "my_string.h"

typedef void *(*memcpy_fn)(void *restrict, const void *restrict, size_t);

void setUp(void)
{
}

void tearDown(void)
{
}

static void check_alignments(memcpy_fn fn)
{
    _Alignas(16) unsigned char src[96];
    _Alignas(16) unsigned char dst[96];
    unsigned char expected[96];

    for (size_t i = 0; i < sizeof(src); i++) {
        src[i] = (unsigned char)(i + 1);
    }
    for (size_t d = 0; d < 8; d++) {
        for (size_t s = 0; s < 8; s++) {
            for (size_t n = 0; n <= 64; n++) {
                memset(dst, 0x55, sizeof(dst));
                memset(expected, 0x55, sizeof(expected));
                memcpy(expected + d, src + s, n);
                TEST_ASSERT_EQUAL_PTR(dst + d, fn(dst + d, src + s, n));
                TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, dst, sizeof(dst));
            }
        }
    }
}

void test_memcpy_all_alignments(void)
{
    check_alignments(my_memcpy_bytes);
    check_alignments(my_memcpy);
}

/* Exact-size heap buffers let AddressSanitizer catch any overrun */
void test_memcpy_exact_heap_buffers(void)
{
    for (size_t n = 1; n <= 64; n++) {
        unsigned char *src = malloc(n);
        unsigned char *dst = malloc(n);

        TEST_ASSERT_NOT_NULL(src);
        TEST_ASSERT_NOT_NULL(dst);
        memset(src, 0x7F, n);
        my_memcpy(dst, src, n);
        TEST_ASSERT_EQUAL_HEX8_ARRAY(src, dst, n);
        free(src);
        free(dst);
    }
}

static void check_strlen(char fill)
{
    _Alignas(16) char buf[96];

    for (size_t off = 0; off < 8; off++) {
        for (size_t len = 0; len <= 64; len++) {
            memset(buf, fill, sizeof(buf));
            buf[off + len] = '\0';
            TEST_ASSERT_EQUAL_UINT(len, my_strlen_bytes(buf + off));
            TEST_ASSERT_EQUAL_UINT(len, my_strlen(buf + off));
        }
    }
}

void test_strlen_all_alignments(void)
{
    check_strlen('a');
}

void test_strlen_unusual_bytes(void)
{
    check_strlen((char)0x01);
    check_strlen((char)0x80);
    check_strlen((char)0xFF);
}

void test_strlen_heap_string(void)
{
    char *s = malloc(6);

    TEST_ASSERT_NOT_NULL(s);
    memcpy(s, "hello", 6);
    TEST_ASSERT_EQUAL_UINT(5, my_strlen(s));
    free(s);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_memcpy_all_alignments);
    RUN_TEST(test_memcpy_exact_heap_buffers);
    RUN_TEST(test_strlen_all_alignments);
    RUN_TEST(test_strlen_unusual_bytes);
    RUN_TEST(test_strlen_heap_string);

    return UNITY_END();
}
