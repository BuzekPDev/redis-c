#include "decoder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/string.h"
#include "resp-types.h"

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

string take_bytes(Input *input, int bytes) {
    string buff = malloc(bytes + 1);

    // underflow
    if (bytes < 0) {
        return NULL;
    }

    // just return the original string and move ptr
    if (bytes > strlen(input->str)) {
        buff = input->str;
        input->str += bytes;
        input->length -= bytes;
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

string take_line(Input *input) {
    for (int i = 0; i < input->length ;i++) {
        // null ptr
        if (input->str == NULL) {
            printf("take_line: null_ptr\n\n");
            break;
        }

        // too far
        if (i > input->length) {
            printf("take_line: len_overflow\n\n");
            break;
        }

        // matches crlf
        if (input->str[i] == '\r') {
            if (input->str[i + 1] == '\n') {
                string buff = take_bytes(input, i);
                take_bytes(input, 2);

                input->length -= i + 1;

                return buff;
            }

            printf("take_line: missing_crlf\n\n");
            break;
        }
    }

    printf("take_line: unknown_err\n\n");

    return NULL;
}

int parse_length(string str) {
    string digits = slice(str, 1, strlen(str));

    if (digits == NULL) {
        return RESP_SYNTAX_ERR;
    }

    return atoi(digits);
}

Input resp_input(string str) {
    return (Input) {
        .length = strlen(str),
        .str = str
    };
}

IncomingMessage err_msg(string errmsg) {
    return (IncomingMessage) {
        .error = errmsg,
        .length = -1
    };
}

RespBlob err_blob(string msg) {
    return (RespBlob) {
        .data = msg,
        .size = -1
    };
}

/**
 * Decodes a bulk string, returning an error blob on any exception
 */
RespBlob decode_bulk(Input *input) {
    string len_line = take_line(input);

    // invalid line
    if (!len_line) {
        return err_blob("INVALID_LINE\n");
    }

    int type = match_type(len_line[0]);

    /**
     * The line must be strictly of type BULK_STRING
     */
    if (type == RESP_SYNTAX_ERR || type != RESP_BULK_STRING) {
        return err_blob("INVALID_TYPE\n");
    }

    int len = parse_length(len_line);

    if (len == RESP_SYNTAX_ERR) {
        return err_blob("INVALID_LENGTH\n");
    }

    string value = take_bytes(input, len);

    // check crlf
    if (input->str[0] != '\r') {
        return err_blob("MISSING_CARRIAGE_RETURN\n");
    }

    if (input->str[1] != '\n') {
        return err_blob("MISSING_NEWLINE\n");
    }

    /**
     * Take the crlf bytes from the input string
     */
    take_bytes(input, 2);

    return (RespBlob) {
        .data = value,
        .size = len
    };
}

/**
 * Decodes an incoming TCP message
 *
 * Redis expects an array of raw encoded bytes (bulk strings) for input
 * All we have to do is parse the array length and individual array items,
 * returning errors on type mismatches and other exceptions
 *
 * An array always starts with "*" and contains it's length
 * A bulk string also contains it's length and starts with "$"
 *
 * The typical message will look like
 * *2\r\n$4\r\nECHO\r\n$20\r\nsome argument string\r\n
 * OR FORMATTED
 *
 * *2
 * $4
 * ECHO
 * $20
 * some argument string
 *
 * this deserializes to a plain string array [ "ECHO", "some argument string" ]
 */
IncomingMessage decode_incoming(Input *input) {
    if (input->length <= 0) {
        printf("INVALID_INPUT_LENGTH\n");
    }

    char fbyte = input->str[0];

    // invalid first byte
    if (!fbyte) {
        printf("MISSING_FIRST_BYTE\n");
    }

    if (fbyte != '*') {
        printf("INVALID_FIRST_BYTE\n");
    }

    string first_line = take_line(input);

    if (!first_line) {
        printf("NO_VALID_LINES\n");
    }

    int length = parse_length(first_line);

    if (length <= 0) {
        printf("EMPTY_COMMAND\n");
    }

    RespBlob *items = malloc(sizeof(RespBlob) * length);
    RespBlob blob;

    for (int i = 0; i < length; i++) {
        blob = decode_bulk(input);

        /**
         * Size -1 blob signals the blob is an error blob
         * an error blob contains an error message on the data property
         */
        if (blob.size == -1) {
            return err_msg(blob.data);
        }

        items[i] = blob;
    }

    return (IncomingMessage) {
        .items = items,
        .length = length,
    };
}