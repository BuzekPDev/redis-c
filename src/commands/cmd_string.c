#ifndef CMD_STR
#define CMD_STR

#include "command.h"
#include <stdio.h>
#include <stdlib.h>
#include "../cache.h"
#include "../utils/string.h"

string set(Arguments *args) {
    string key = args->items[1];
    string value = args->items[2];

    sc_set(key, value);

    return str("+OK\r\n");
}

string get(Arguments *args) {
    string key = args->items[1];

    CacheEntry *entry = sc_get(key);

    if (!entry) {
        return str("+ERR_NOT_FOUND\r\n");
    }

    int maxlen = snprintf(NULL, 0, "$%ld\r\n%s\r\n", entry->value.len, entry->value.value);
    char *resbuf = malloc(maxlen + 1);
    snprintf(resbuf, maxlen + 1, "$%ld\r\n%s\r\n", entry->value.len, entry->value.value);

    return str(resbuf);
}

void init_str_cmd() {
    define_command("GET", 1, get);
    define_command("SET", 2, set);
}

#endif