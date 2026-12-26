#ifndef CMD_STR
#define CMD_STR

#include "command.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../cache.h"
#include "../utils/string.h"

static int64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

string set(Arguments *args) {
    string key = args->items[1];
    string value = args->items[2];
    int ttl = -1;
    string xflag;

    if (args->len > 4) {
        xflag = args->items[3];
        printf("flag: %s\n", xflag.value);

        if (strcmp(xflag.value, "PX") == 0) {
            ttl = atoi(args->items[4].value);
        } else if (strcmp(xflag.value, "EX") == 0) {
            ttl = atoi(args->items[4].value) * 1000;
        }
    }


    sc_set(key, value, ttl);

    return str("+OK\r\n");
}

string get(Arguments *args) {
    string key = args->items[1];

    CacheEntry *entry = sc_get(key);

    if (!entry) {
        return str("+ERR_NOT_FOUND\r\n");
    }

    printf("ttl: %d\n", entry->ttl);
    printf("created_at: %ld\n", entry->created_at);

    if (entry->expires && now_ms() - entry->created_at > entry->ttl) {
        return str("$-1\r\n");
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