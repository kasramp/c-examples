#include "unity.h"
#include "intbuf.h"

void setUp(void)
{
}

void tearDown(void)
{
}

void test_create_sets_count_and_zeroes_items(void)
{
    struct int_buf *buf = int_buf_create(3);
    TEST_ASSERT_NOT_NULL(buf);
    TEST_ASSERT_EQUAL_UINT(3, buf->count);
    for (size_t i = 0; i < buf->count; i++) {
        TEST_ASSERT_EQUAL_INT(0, buf->items[i]);
    }
    int_buf_free(buf);
}

void test_set_then_get_returns_value(void)
{
    struct int_buf *buf = int_buf_create(4);
    int value = 0;
    TEST_ASSERT_NOT_NULL(buf);
    TEST_ASSERT_EQUAL_INT(0, int_buf_set(buf, 2, 42));
    TEST_ASSERT_EQUAL_INT(0, int_buf_get(buf, 2, &value));
    TEST_ASSERT_EQUAL_INT(42, value);
    int_buf_free(buf);
}

void test_out_of_range_index_is_rejected(void)
{
    struct int_buf *buf = int_buf_create(4);
    int value = 7;
    TEST_ASSERT_NOT_NULL(buf);
    TEST_ASSERT_EQUAL_INT(-1, int_buf_set(buf, 4, 1));
    TEST_ASSERT_EQUAL_INT(-1, int_buf_get(buf, 4, &value));
    TEST_ASSERT_EQUAL_INT(7, value);
    int_buf_free(buf);
}

void test_sum_adds_all_items(void)
{
    struct int_buf *buf = int_buf_create(4);
    TEST_ASSERT_NOT_NULL(buf);
    for (size_t i = 0; i < buf->count; i++) {
        int_buf_set(buf, i, (int)i * 10);
    }
    TEST_ASSERT_EQUAL_INT(60, (int)int_buf_sum(buf));
    int_buf_free(buf);
}

void test_create_rejects_overflowing_count(void)
{
    TEST_ASSERT_NULL(int_buf_create((size_t)-1));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_sets_count_and_zeroes_items);
    RUN_TEST(test_set_then_get_returns_value);
    RUN_TEST(test_out_of_range_index_is_rejected);
    RUN_TEST(test_sum_adds_all_items);
    RUN_TEST(test_create_rejects_overflowing_count);

    return UNITY_END();
}
