#include <inttypes.h>
#include <stdio.h>
#include "player.h"

int main(void)
{
    struct player alice = {
        .id = 7, .name = "alice", .score = -2, .level = 3
    };
    uint8_t buf[64];
    size_t len = 0;

    if (!player_encode(&alice, buf, sizeof(buf), &len)) {
        return 1;
    }
    printf("%zu bytes:", len);
    for (size_t i = 0; i < len; i++) {
        printf(" %02x", (unsigned)buf[i]);
    }
    printf("\n");

    struct player copy;
    if (!player_decode(&copy, buf, len)) {
        return 1;
    }
    printf("decoded: id=%" PRIu32 " name=%s score=%" PRId32 " level=%u\n",
           copy.id, copy.name, copy.score, (unsigned)copy.level);
    player_free(&copy);
    return 0;
}
