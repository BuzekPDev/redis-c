#ifndef CACHE_H
#define CACHE_H

#include "utils/string.h"

typedef enum {
    OK,
    ERR
} CacheOperationStatus;

typedef struct {
    string key;
    string value;
} CacheEntry;

typedef struct {
    CacheEntry entries[512];
    int length;
} Cache;

// sc - string cache
CacheEntry *sc_get(string key);
CacheOperationStatus sc_set(string key, string value);
CacheOperationStatus sc_remove(string key);

#endif
