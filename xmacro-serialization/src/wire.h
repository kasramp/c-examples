#ifndef WIRE_H
#define WIRE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CTYPE_U8  uint8_t
#define CTYPE_U32 uint32_t
#define CTYPE_I32 int32_t
#define CTYPE_STR char *

struct writer {
    uint8_t *data;
    size_t cap;
    size_t len;
};

struct reader {
    const uint8_t *data;
    size_t len;
    size_t pos;
};

bool put_U8(struct writer *w, const uint8_t *v);
bool put_U32(struct writer *w, const uint32_t *v);
bool put_I32(struct writer *w, const int32_t *v);
bool put_STR(struct writer *w, char *const *v);

bool get_U8(struct reader *r, uint8_t *v);
bool get_U32(struct reader *r, uint32_t *v);
bool get_I32(struct reader *r, int32_t *v);
bool get_STR(struct reader *r, char **v);

void drop_U8(uint8_t *v);
void drop_U32(uint32_t *v);
void drop_I32(int32_t *v);
void drop_STR(char **v);

#endif
