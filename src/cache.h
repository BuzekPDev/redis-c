#ifndef CACHE_H
#define CACHE_H

#include "utils/string.h"
#include "stdbool.h"

typedef enum {
    OK,
    ERR
} CacheOperationStatus;

typedef struct {
    string key;
    string value;
    bool expires;
    time_t created_at;
    int ttl;
} CacheEntry;

typedef struct {
    CacheEntry entries[512];
    int length;
} Cache;

// sc - string cache
CacheEntry *sc_get(string key);
CacheOperationStatus sc_set(string key, string value, int ttl);
CacheOperationStatus sc_remove(string key);

#endif
