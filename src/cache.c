#include "cache.h"
#include "utils/string.h"
#include <string.h>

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

CacheOperationStatus sc_set(string key, string value) {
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

    cache.entries[cache.length++] = (CacheEntry) {
        .key = key,
        .value = value
    };

    return OK;
}