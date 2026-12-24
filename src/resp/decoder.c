#include "decoder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/string.h"

string slice(string str, size_t start, size_t end) {
    string buff = malloc(end - start + 1);

    int len = strlen(str);

    for (int i = start; i < end; i++) {
        if (i < 0) continue;
        if (i > len - 1) break;

        buff[i - start] = str[i];
    }

    buff[end - start] = '\0';

    return buff;
}

string take(string str, size_t bytes) {
    string buff = malloc(bytes + 1);
    int len = strlen(str);

    for (int i = 0; i < bytes; i++) {
        if (i > len-1) break;

        buff[i] = str[i];
    }

    buff[bytes] = '\0';

    return buff;
}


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

void print_msg(RespMessage *msg, int depth) {
    string spaces = malloc(depth);

    for (int i = 0; i < (depth*7)+2; i++) {
        spaces[i] = ' ';
    }

    spaces[depth*7+2] = '\0';

    printf("%s{\n", spaces);
    printf("%s  type: %d,\n", spaces, msg->type);
    printf("%s  category: %d,\n", spaces, msg->category);
    printf("%s  data: {\n", spaces);

    switch (msg->type) {
        case RESP_SIMPLE_STRING:
        case RESP_SIMPLE_ERROR:
        case RESP_BULK_STRING:
        case RESP_NULL_BULK_STRING:
            printf("%s    blob: {\n", spaces);
            printf("%s      data: %s,\n", spaces, msg->data.blob.data);
            printf("%s      size: %d\n", spaces, msg->data.blob.size);
            printf("%s    }\n", spaces);

            break;
        case RESP_ARRAY:
            printf("%s    array: {\n", spaces);
            printf("%s      items: [\n", spaces);

            for (int i = 0; i < msg->data.array.length; i++) {
                print_msg(&msg->data.array.items[i], depth+1);
            }

            printf("%s      ],\n", spaces);
            printf("%s      length: %d\n", spaces, msg->data.array.length);
            printf("%s    }\n", spaces);
            break;
        default:
            break;
    }

    printf("%s  }\n", spaces);
    printf("%s}\n", spaces);
}

int main() {
    const string simple_string = "+PING\r\n";
    const string bulk_string = "$4\r\nPING\r\n";
    const string array = "*3\r\n$4\r\nPING\r\n+PONG\r\n*2\r\n*1\r\n+NESTED MESSAGE\r\n$18\r\nNESTED BULK STRING\r\n";

    RespInput input = resp_input(array);
    RespMessage msg = resp_decode(&input);

    print_msg(&msg, 0);

    return 0;
}