#include "player.h"

bool player_encode(const struct player *in, uint8_t *buf, size_t cap,
                   size_t *len)
{
    struct writer w = { buf, cap, 0 };

#define ENCODE_FIELD(type, name)    \
    if (!put_##type(&w, &in->name)) { \
        return false;               \
    }
    PLAYER_FIELDS(ENCODE_FIELD)
#undef ENCODE_FIELD

    *len = w.len;
    return true;
}

bool player_decode(struct player *out, const uint8_t *buf, size_t len)
{
    struct reader r = { buf, len, 0 };
    *out = (struct player){0};

#define DECODE_FIELD(type, name)     \
    if (!get_##type(&r, &out->name)) { \
        goto fail;                   \
    }
    PLAYER_FIELDS(DECODE_FIELD)
#undef DECODE_FIELD

    if (r.pos == r.len) {
        return true;
    }

fail:
    player_free(out);
    return false;
}

void player_free(struct player *p)
{
#define DROP_FIELD(type, name) drop_##type(&p->name);
    PLAYER_FIELDS(DROP_FIELD)
#undef DROP_FIELD
}
