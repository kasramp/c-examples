#include <stdlib.h>
#include <string.h>
#include "unity.h"
#include "player.h"

static const struct player alice = {
    .id = 7, .name = "alice", .score = -2, .level = 3
};

static const uint8_t alice_wire[] = {
    0x07, 0x00, 0x00, 0x00,             /* id */
    0x05, 0x00, 'a', 'l', 'i', 'c', 'e', /* name */
    0xfe, 0xff, 0xff, 0xff,             /* score */
    0x03                                /* level */
};

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_encode_layout(void)
{
    uint8_t buf[64];
    size_t len = 0;

    TEST_ASSERT_TRUE(player_encode(&alice, buf, sizeof(buf), &len));
    TEST_ASSERT_EQUAL_UINT(sizeof(alice_wire), len);
    TEST_ASSERT_EQUAL_HEX8_ARRAY(alice_wire, buf, len);
}

static void test_round_trip(void)
{
    struct player out;

    TEST_ASSERT_TRUE(player_decode(&out, alice_wire, sizeof(alice_wire)));
    TEST_ASSERT_EQUAL_UINT32(alice.id, out.id);
    TEST_ASSERT_EQUAL_STRING(alice.name, out.name);
    TEST_ASSERT_EQUAL_INT32(alice.score, out.score);
    TEST_ASSERT_EQUAL_UINT8(alice.level, out.level);
    player_free(&out);
}

static void test_small_buffer(void)
{
    uint8_t buf[sizeof(alice_wire)];
    size_t len = 0;

    for (size_t cap = 0; cap < sizeof(alice_wire); cap++) {
        TEST_ASSERT_FALSE(player_encode(&alice, buf, cap, &len));
    }
}

static void test_truncated_input(void)
{
    for (size_t len = 0; len < sizeof(alice_wire); len++) {
        /* The data ends where the allocation ends, so ASan sees over-reads */
        uint8_t *block = malloc(len + 1);
        TEST_ASSERT_NOT_NULL(block);
        memcpy(block + 1, alice_wire, len);

        struct player out;
        TEST_ASSERT_FALSE(player_decode(&out, block + 1, len));
        TEST_ASSERT_NULL(out.name);
        free(block);
    }
}

static void test_bad_input(void)
{
    uint8_t wire[sizeof(alice_wire) + 1] = {0};
    struct player out;

    /* one trailing byte */
    memcpy(wire, alice_wire, sizeof(alice_wire));
    TEST_ASSERT_FALSE(player_decode(&out, wire, sizeof(wire)));

    /* NUL byte inside the name */
    wire[7] = '\0';
    TEST_ASSERT_FALSE(player_decode(&out, wire, sizeof(alice_wire)));

    /* name length far bigger than the message */
    wire[4] = 0xff;
    wire[5] = 0xff;
    TEST_ASSERT_FALSE(player_decode(&out, wire, sizeof(alice_wire)));
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_encode_layout);
    RUN_TEST(test_round_trip);
    RUN_TEST(test_small_buffer);
    RUN_TEST(test_truncated_input);
    RUN_TEST(test_bad_input);

    return UNITY_END();
}
