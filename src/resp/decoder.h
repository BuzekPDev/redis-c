#ifndef RESP_DECODE_H
#define RESP_DECODE_H

#include "../utils/string.h"
#include <string.h>
#include "types.h"

typedef enum {
    RESP_SYNTAX_ERR = -2,
    RESP_OK
} DecodingStatus;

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

#endif
