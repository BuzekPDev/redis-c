#include "cache.h"
#include "utils/string.h"
#include <string.h>
#include <time.h>

Cache cache = {
    .length = 0
};

CacheEntry *sc_get(string key) {
    CacheEntry *entry;

    for (int i = 0; i < cache.length; i++) {
        entry = &cache.entries[i];

        if (entry == NULL) {
            return NULL;
        }

        if (strcmp(key.value, entry->key.value) == 0) {
            return entry;
        }
    }

    return NULL;
}

static int64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

CacheOperationStatus sc_set(string key, string value, int ttl) {
    CacheEntry *entry;

    for (int i = 0; i < cache.length; i++) {
        entry = &cache.entries[i];

        if (entry == NULL) {
            return ERR;
        }

        if (strcmp(key.value, entry->key.value) == 0) {
            entry->value = value;
            return OK;
        }
    }

    if (cache.length == 512) {
        return ERR;
    }

    CacheEntry ce = (CacheEntry){
        .key = key,
        .value = value,
        .expires = ttl > 0,
        .created_at = now_ms(),
        .ttl = ttl
    };

    cache.entries[cache.length++] = ce;

    return OK;
}