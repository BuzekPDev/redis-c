#ifndef RESP_TYPES_H
#define RESP_TYPES_H

#include "../utils/string.h"

typedef enum {
    RESP_SIMPLE_STRING,
    RESP_SIMPLE_ERROR,
    RESP_NULL,
    RESP_BULK_STRING,
    RESP_NULL_BULK_STRING,
    RESP_ARRAY
} DataType;

typedef enum {
    RESP_SIMPLE,
    RESP_BULK,
    RESP_AGGREGATE
} DataCategory;

typedef struct OutgoingMessage OutgoingMessage;

typedef struct {
    OutgoingMessage *items;
    int length;
} RespArray;

typedef struct {
    string data;
    int size;
} RespBlob;

typedef struct OutgoingMessage {
    DataType type;
    DataCategory category;
    union {
        RespArray array;
        RespBlob blob;
    } data;
} OutgoingMessage;

typedef struct {
    int length;
    RespBlob *items;
    string error;
} IncomingMessage;

#endif
