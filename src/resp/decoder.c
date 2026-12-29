#include "decoder.h"
#include "../utils/string.h"
#include <stdbool.h>
#include <stdio.h>

string take_line(string *input) {
  for (int i = 0; i < input->len; i++) {
    // null ptr
    if (input->value == NULL) {
      printf("take_line: null_ptr\n\n");
      break;
    }

    // too far
    if (i > input->len) {
      printf("take_line: len_overflow\n\n");
      break;
    }

    // matches crlf
    if (input->value[i] == '\r') {
      if (input->value[i + 1] == '\n') {
        string buff = strtakebytes(input, i);
        strtakebytes(input, 2);
        return buff;
      }

      printf("take_line: missing_crlf\n\n");
      break;
    }
  }

  printf("take_line: unknown_err\n\n");

  return (string){
      .len = -1,
  };
}

size_t parse_len(string *line) {
  string digits = strslice(line, 1, line->len);

  if (digits.len == -1) {
    return 0;
  }

  return atoi(digits.value);
};

string errstr(const char *errmsg) {
    return (string) {
        .len = -1,
        .value = strdup(errmsg)
    };
}

string decode_bs_input(string *input) {
    string len_line = take_line(input);

    // invalid line
    if (len_line.value == NULL) {
        return errstr("INVALID_LINE\n");
    }

    if (len_line.value[0] != '$') {
        return errstr("INVALID_TYPE\n");
    }

    int len = parse_len(&len_line);

    if (len == 0) {
        return errstr("INVALID_LENGTH\n");
    }

    string value = strtakebytes(input, len);

    // check crlf
    if (input->value[0] != '\r') {
        return errstr("MISSING_CARRIAGE_RETURN\n");
    }

    if (input->value[1] != '\n') {
        return errstr("MISSING_NEWLINE\n");
    }

    /**
     * Take the crlf bytes from the input string
     */
    strtakebytes(input, 2);

    return value;
};

/**
 * Decodes an incoming TCP message as a bulk string array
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
Arguments decode_bsa_input(string *input) {
    if (input->len <= 0) {
        printf("INVALID_INPUT_LENGTH\n");
    }

    string first_line = take_line(input);

    if (first_line.len <= 0) {
        printf("NO_VALID_LINES\n");
    }

    int length = parse_len(&first_line);

    if (length <= 0) {
        printf("EMPTY_COMMAND\n");
    }

    Arguments args = {
        .items = malloc(sizeof(string) * length),
        .len = length
    };

    string arg;

    for (int i = 0; i < length; i++) {
        arg = decode_bs_input(input);

        /**
         * Size -1 blob signals the blob is an error blob
         * an error blob contains an error message on the data property
         */
        if (arg.len == -1) {
            return (Arguments) {
                .len = -1
            };
        }

        args.items[i] = arg;
    }

    return args;
};

Arguments decode_inline_input(string *input) { return (Arguments){}; };

Arguments resp_decode(string *input) {

    if (!input->len) {
        return (Arguments){.len = -1};
    }


    if (input->value[0] == '*') {
        return decode_bsa_input(input);
    }

    return decode_inline_input(input);
};