#include "unity.h"
#include "dot.h"

void setUp(void)
{
}

void tearDown(void)
{
}

void test_scalar_basic(void)
{
    float a[] = {1.0f, 2.0f, 3.0f};
    float b[] = {4.0f, 5.0f, 6.0f};
    TEST_ASSERT_EQUAL_FLOAT(32.0f, dot_scalar(a, b, 3));
}

void test_scalar_empty(void)
{
    float a[1] = {0.0f};
    TEST_ASSERT_EQUAL_FLOAT(0.0f, dot_scalar(a, a, 0));
}

void test_dispatch_matches_scalar_for_all_lengths(void)
{
    float a[40];
    float b[40];
    for (size_t i = 0; i < 40; i++) {
        a[i] = (float)((int)(i % 7) - 3);
        b[i] = (float)((int)(i % 5) + 1);
    }
    for (size_t n = 0; n <= 40; n++) {
        TEST_ASSERT_EQUAL_FLOAT(dot_scalar(a, b, n), dot(a, b, n));
    }
}

void test_avx2_matches_scalar(void)
{
#ifdef DOT_HAVE_AVX2
    if (!dot_avx2_available()) {
        TEST_IGNORE_MESSAGE("CPU has no AVX2");
    }
    float a[37];
    float b[37];
    for (size_t i = 0; i < 37; i++) {
        a[i] = (float)(i % 9);
        b[i] = (float)((int)(i % 4) - 2);
    }
    TEST_ASSERT_EQUAL_FLOAT(dot_scalar(a, b, 37), dot_avx2(a, b, 37));
#else
    TEST_IGNORE_MESSAGE("not an x86-64 GCC build");
#endif
}

void test_unaligned_input(void)
{
    float buf_a[20];
    float buf_b[20];
    for (size_t i = 0; i < 20; i++) {
        buf_a[i] = (float)i;
        buf_b[i] = 2.0f;
    }
    /* start at index 1 so the pointers are not 32-byte aligned */
    TEST_ASSERT_EQUAL_FLOAT(dot_scalar(buf_a + 1, buf_b + 1, 19),
                            dot(buf_a + 1, buf_b + 1, 19));
}

void test_impl_name_matches_availability(void)
{
    const char *expected = dot_avx2_available() ? "avx2" : "scalar";
    TEST_ASSERT_EQUAL_STRING(expected, dot_impl_name());
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_scalar_basic);
    RUN_TEST(test_scalar_empty);
    RUN_TEST(test_dispatch_matches_scalar_for_all_lengths);
    RUN_TEST(test_avx2_matches_scalar);
    RUN_TEST(test_unaligned_input);
    RUN_TEST(test_impl_name_matches_availability);
    return UNITY_END();
}
