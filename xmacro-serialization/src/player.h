#ifndef PLAYER_H
#define PLAYER_H

#include "wire.h"

#define PLAYER_FIELDS(X) \
    X(U32, id)           \
    X(STR, name)         \
    X(I32, score)        \
    X(U8, level)

#define DECLARE_FIELD(type, name) CTYPE_##type name;

struct player {
    PLAYER_FIELDS(DECLARE_FIELD)
};

bool player_encode(const struct player *in, uint8_t *buf, size_t cap,
                   size_t *len);
bool player_decode(struct player *out, const uint8_t *buf, size_t len);
void player_free(struct player *p);

#endif
