#ifndef DECODER_H
#define DECODER_H

#include <stdbool.h>
#include <stddef.h>
#include "../utils/string.h"

typedef struct {
    string *items;
    size_t len;
} Arguments;

string take_line(string *input);
size_t parse_len(string *line);
bool expect(string exp, string s);

string decode_bs_input(string *input);
Arguments decode_bsa_input(string *input);
Arguments decode_inline_input(string *input);

Arguments resp_decode(string *input);


#endif
