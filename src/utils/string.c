#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "string.h"

string strslice(const string *str, size_t start, size_t end) {
    size_t len = end - start;

    /**
     * clamp len to str.len
     */
    if (len > str->len) {
        len = str->len;
    }

    // invalid string
    if (len <= 0) {
        return (string) {
            .value = NULL,
            .len = -1
        };
    }

    string buff = {
        .value = malloc(len + 1),
        .len = len
    };

    for (int i = start; i < end; i++) {
        if (i < 0) continue;

        buff.value[i - start] = str->value[i];
    }

    buff.value[len] = '\0';

    return buff;
}

string strbytes(const string *str, size_t bytes) {
    /**
     * clamp to max str.len bytes
     */
    int len = bytes < str->len
        ? bytes
        : str->len;

    /**
     * allocate bytes + terminal
     */
    string buff = {
        .value = malloc(len),
        .len = len
    };

    for (int i = 0; i < len; i++) {
        buff.value[i] = str->value[i];
    }

    // append terminal
    buff.value[len] = '\0';

    return buff;
}

void strtoslice(string *str, size_t start, size_t end) {
    size_t len = end - start;

    /**
     * clamp len to str.len
     */
    if (len > str->len) {
        len = str->len;
    }

    // invalid length
    if (len <= 0) {
        str->value[0] = '\0';
        str->len = len;
        return;
    }

    // move slice
    if (start > 0) {
        memmove(
            str->value,
            str->value + start,
            len
        );
    }

    str->value[len] = '\0';
    str->len = len;
};

string strtakebytes(string *str, size_t bytes) {
    int len = bytes > str->len
        ? str->len
        : bytes;

    // invalid length
    if (len <= 0) {
        return (string) {
            .len = 0,
            .value = NULL
        };
    }

    string buff = {
         malloc(len + 1),
        .len = len
    };

    memmove(
        buff.value,
        str->value,
        len
    );

    str->value += len;
    str->len -= len;

    return buff;
};

string str(const char *val) {
    return (string) {
        .value = strdup(val),
        .len = strlen(val)
    };
}
