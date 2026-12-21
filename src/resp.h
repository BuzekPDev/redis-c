#ifndef RESP_H
#define RESP_H

#include <stdint.h>

typedef enum {
    RESP_PARSE_OK,
    RESP_PARSE_ERR
} RespParseStatus;

typedef enum {
    RESP_SIMPLE,
    RESP_BULK,
    RESP_AGGREGATE
} RespCategory;

typedef enum {
    // simple
    RESP_SSTRING, RESP_SERROR, RESP_INTEGER, RESP_NULL,
    RESP_BOOLEAN, RESP_DOUBLE, RESP_BIG_NUM,

    // bulk
    RESP_BSTRING, RESP_NBSTRING, RESP_BERROR, RESP_VSTRING,

    // aggregate
    RESP_ARRAY, RESP_MAP, RESP_ATTRIBUTE, RESP_SET, RESP_PUSH
} RespDataType;

typedef struct RespMessage RespMessage;

typedef struct {
    char *value;
    int length;
} RespString;

typedef struct {
    RespMessage *items;
    int count;
} RespArray;

typedef struct RespMessage {
    RespDataType type;
    RespParseStatus status;
    union {
        RespArray array;
        RespString string;
    } as;
} RespMessage;

typedef struct {
    const char *str;
    int cursor;
} ParseState;

int match_type(char *line);
char *str_slice(const char *str, int start, int end);

int take_line(ParseState *state, char **buff);
int take_bytes(int count, ParseState *state, char **buff);
int expect_crlf(ParseState *state);

RespMessage resp_decode(ParseState *state);
RespMessage decode_sstring(ParseState *state);
RespMessage decode_integer(ParseState *state);
RespMessage decode_bstring(ParseState *state);
RespMessage decode_array(ParseState *state);
RespMessage resp_decode(ParseState *state);

char *resp_encode(const RespMessage *msg);
char *encode_sstring(const RespMessage *msg);
char *encode_integer(const RespMessage *msg);
char *encode_bstring(const RespMessage *msg);
char *encode_array(const RespMessage *msg);
char *resp_encode(const RespMessage *msg);

#endif
