

#include "../utils/string.h"
#include <string.h>

typedef enum {
    RESP_SYNTAX_ERR = -2,
    RESP_OK
} DecodingStatus;

typedef enum {
    RESP_SIMPLE_STRING,
    RESP_SIMPLE_ERROR,
    RESP_NULL,
    RESP_BULK_STRING,
    RESP_NULL_BULK_STRING,
    RESP_ARRAY
} RespDataType;

typedef enum {
    RESP_SIMPLE,
    RESP_BULK,
    RESP_AGGREGATE
} RespDataCategory;

typedef struct RespMessage RespMessage;

typedef struct {
    RespMessage *items;
    int length;
} RespArray;

typedef struct {
    char *data;
    int size;
} RespBlob;

typedef struct RespMessage {
    RespDataType type;
    RespDataCategory category;
    union {
        RespArray array;
        RespBlob blob;
    } data;
} RespMessage;

typedef struct {
    string str;
    int length;
} RespInput;

int match_category(char c);
int match_type(char c);

int parse_len(RespInput *input);
string take_line(RespInput *input);
string take_bytes(RespInput *input, int bytes);
int parse_length(string line);

RespInput resp_input(string str);

RespMessage resp_decode(RespInput *input);

RespMessage decode_simple(RespInput *input);
RespMessage decode_bulk(RespInput *input);
RespMessage decode_aggregate(RespInput *input);

RespMessage resp_decode(RespInput *input);
