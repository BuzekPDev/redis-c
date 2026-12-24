#ifndef RESP_DECODE_H
#define RESP_DECODE_H

#include "../utils/string.h"
#include <string.h>
#include "resp-types.h"

typedef enum {
    RESP_SYNTAX_ERR = -2,
    RESP_OK
} DecodingStatus;

typedef struct {
    string str;
    int length;
} Input;

int match_category(char c);
int match_type(char c);

int parse_len(Input *input);
string take_line(Input *input);
string take_bytes(Input *input, int bytes);
int parse_length(string line);

Input resp_input(string str);

Message resp_decode(Input *input);

Message decode_simple(Input *input);
Message decode_bulk(Input *input);
Message decode_aggregate(Input *input);

Message resp_decode(Input *input);

Message decode_incoming(Input *input);

#endif
