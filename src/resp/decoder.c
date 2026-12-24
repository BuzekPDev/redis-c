#include "decoder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/string.h"

RespMessage err_msg(string errmsg) {
    return (RespMessage) {
        .type = RESP_SIMPLE_ERROR,
        .category = RESP_SIMPLE,
        .data.blob = {
            .data = errmsg,
            .size = strlen(errmsg)
        }
    };
}

int match_category(char c) {
    switch (c) {
        case '+':           return RESP_SIMPLE;
        case '$':           return RESP_BULK;
        case '*':           return RESP_AGGREGATE;
    }

    printf("invalid_category: \"%c\"\n\n", c);
    return RESP_SYNTAX_ERR;
}

int match_type(char c) {
    switch (c) {
        case '+':           return RESP_SIMPLE_STRING;
        case '$':           return RESP_BULK_STRING;
        case '*':           return RESP_ARRAY;
    }

    return RESP_SYNTAX_ERR;
}

string take_bytes(RespInput *input, int bytes) {
    string buff = malloc(bytes + 1);

    // underflow
    if (bytes < 0) {
        return NULL;
    }

    // just return the original string and move ptr
    if (bytes > strlen(input->str)) {
        buff = input->str;
        input->str += bytes;
        return buff;
    }

    for (int i = 0; i < bytes; i++) {
        if (input->str[i]) {
            buff[i] = input->str[i];
        } else {
            // resize buff
            buff = realloc(buff, i);
            // update bytes count, adjust for the NULL byte
            bytes = i - 1;
            break;
        };
    }

    // move ptr
    input->str += bytes;
    // add terminal
    buff[bytes] = '\0';

    return buff;
}

string take_line(RespInput *input) {
    for (int i = 0; i < input->length ;i++) {
        // null ptr
        if (input->str == NULL) {
            printf("take_line: null_ptr\n");
            break;
        }

        // too far
        if (i > input->length) {
            printf("take_line: len_overflow\n");
            break;
        }

        // matches crlf
        if (input->str[i] == '\r') {
            if (input->str[i + 1] == '\n') {
                string buff = take_bytes(input, i);
                take_bytes(input, 2);

                return buff;
            }

            printf("take_line: missing_crlf\n");
            break;
        }
    }

    printf("take_line: unknown_err\n");

    return NULL;
}

int parse_length(string str) {
    string digits = slice(str, 1, strlen(str));

    if (digits == NULL) {
        return RESP_SYNTAX_ERR;
    }

    return atoi(digits);
}

RespInput resp_input(string str) {
    return (RespInput) {
        .length = strlen(str),
        .str = str
    };
}

RespMessage decode_simple(RespInput *input) {
    string line = take_line(input);

    // invalid line
    if (!line) {
        return err_msg("INVALID_LINE");
    }

    int type = match_type(line[0]);

    // invalid type
    if (type == RESP_SYNTAX_ERR) {
        return err_msg("INVALID_TYPE");
    }

    // increment ptr
    line++;

    RespMessage msg = {
        .category = RESP_SIMPLE,
        .type = RESP_SIMPLE_STRING,
        .data.blob.data = line,
        .data.blob.size = strlen(line)
    };

    return msg;
}

RespMessage decode_bulk(RespInput *input) {
    string len_line = take_line(input);

    // invalid line
    if (!len_line) {
        return err_msg("INVALID_LINE");
    }

    int type = match_type(len_line[0]);

    // invalid type
    if (type == RESP_SYNTAX_ERR) {
        return err_msg("INVALID_TYPE");
    }

    int len = parse_length(len_line);

    if (len == RESP_SYNTAX_ERR) {
        return err_msg("INVALID_LENGTH");
    }

    if (type == RESP_BULK_STRING && len == -1) {
        type = RESP_NULL_BULK_STRING;
    }

    string value = take_bytes(input, len);

    // check crlf
    if (input->str[0] != '\r') {
        return err_msg("MISSING_CARRIAGE_RETURN");
    }

    if (input->str[1] != '\n') {
        return err_msg("MISSING_NEWLINE");
    }

    // take 2 bytes (crlf)
    take_bytes(input, 2);

    RespMessage msg = {
        .category = RESP_BULK,
        .type = type,
        .data.blob = {
            .data = value,
            .size = len
        }
    };

    return msg;
}


RespMessage decode_array(RespInput *input, int length) {
    RespMessage *items = malloc(sizeof(RespMessage) * length);

    for (int i = 0; i < length; i++) {
        items[i] = resp_decode(input);
    }

    return (RespMessage) {
        .category = RESP_AGGREGATE,
        .type = RESP_ARRAY,
        .data.array = {
            .items = items,
            .length = length
        }
    };
}

RespMessage decode_aggregate(RespInput *input) {
    string len_line = take_line(input);

    // invalid line
    if (!len_line) {
        return err_msg("INVALID_LINE");
    }

    int type = match_type(len_line[0]);

    // invalid type
    if (type == RESP_SYNTAX_ERR) {
        return err_msg("INVALID_TYPE");
    }

    int len = parse_length(len_line);

    if (len == RESP_SYNTAX_ERR) {
        return err_msg("INVALID_LENGTH");
    }

    switch (type) {
        case RESP_ARRAY:           return decode_array(input, len);
    }

    return err_msg("UNIMPLEMENTED_TYPE");
}

RespMessage resp_decode(RespInput *input) {

    if (input->length <= 0) {
        return err_msg("INVALID_INPUT_LENGTH");
    }

    char fbyte = input->str[0];

    // invalid first byte
    if (!fbyte) {
        return err_msg("INVALID_FIRST_BYTE");
    }

    int category = match_category(fbyte);

    switch (category) {
        case RESP_SIMPLE:               return decode_simple(input);
        case RESP_BULK:                 return decode_bulk(input);
        case RESP_AGGREGATE:            return decode_aggregate(input);
    }

    return err_msg("INVALID_CATEGORY");
}