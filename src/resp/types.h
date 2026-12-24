#ifndef RESP_TYPES_H
#define RESP_TYPES_H

typedef enum {
    RESP_SIMPLE_STRING,
    RESP_SIMPLE_ERROR,
    RESP_NULL,
    RESP_BULK_STRING,
    RESP_NULL_BULK_STRING,
    RESP_ARRAY
} RespDataType;

typedef enum {
    RESP_SIMPLE,
    RESP_BULK,
    RESP_AGGREGATE
} RespDataCategory;

typedef struct RespMessage RespMessage;

typedef struct {
    RespMessage *items;
    int length;
} RespArray;

typedef struct {
    char *data;
    int size;
} RespBlob;

typedef struct RespMessage {
    RespDataType type;
    RespDataCategory category;
    union {
        RespArray array;
        RespBlob blob;
    } data;
} RespMessage;

#endif
