#include "encoder.h"
#include "resp-types.h"
#include <stdio.h>
#include <string.h>

string type_signature(DataType type) {
    switch (type) {
        case RESP_SIMPLE_STRING:                return "+";
        case RESP_SIMPLE_ERROR:                 return "-";
        case RESP_BULK_STRING:                  return "$";
        case RESP_ARRAY:                        return "*";
        default:                                break;
    }

    return NULL;
}

// append crlf
string to_line(string str) {
    return strcat(str, "\r\n\0");
}

string encode_simple(OutgoingMessage *msg) {
    string sig = type_signature(msg->type);
    if (!sig) {
        return strdup("-INVALID_SIGNATURE\r\n");
    }

    int len = msg->data.blob.size;
    // sig (1) + data (len) + "\r\n" (2) + '\0' (1)
    size_t total = 1 + (size_t)len + 2 + 1;
    string encoded = malloc(total);
    if (!encoded) {
        return NULL;
    }

    encoded[0] = sig[0];
    memcpy(encoded + 1, msg->data.blob.data, (size_t)len);
    memcpy(encoded + 1 + len, "\r\n", 3); // includes '\0'
    return encoded;
}

string encode_bulk(OutgoingMessage *msg) {
    string sig = type_signature(msg->type);
    if (!sig) {
        return strdup("-INVALID_SIGNATURE\r\n");
    }

    int len = msg->data.blob.size;
    int header_len = snprintf(NULL, 0, "%s%d\r\n", sig, len);
    // header + payload + "\r\n" + '\0'
    size_t total = (size_t)header_len + (size_t)len + 2 + 1;
    string encoded = malloc(total);
    if (!encoded) {
        return NULL;
    }

    snprintf(encoded, total, "%s%d\r\n", sig, len);
    memcpy(encoded + header_len, msg->data.blob.data, (size_t)len);
    memcpy(encoded + header_len + len, "\r\n", 3); // includes '\0'
    return encoded;
}

string encode_aggregate(OutgoingMessage *msg) {
    string sig = type_signature(msg->type);
    if (!sig) {
        return strdup("-INVALID_SIGNATURE\r\n");
    }

    int count = msg->data.array.length;
    int header_len = snprintf(NULL, 0, "%s%d\r\n", sig, count);
    size_t used = (size_t)header_len;
    string encoded = malloc(used + 1);
    if (!encoded) {
        return NULL;
    }

    snprintf(encoded, used + 1, "%s%d\r\n", sig, count);

    for (int i = 0; i < count; i++) {
        string item = resp_encode(&msg->data.array.items[i]);
        if (!item) {
            free(encoded);
            return NULL;
        }

        size_t item_len = strlen(item);
        string grown = realloc(encoded, used + item_len + 1);
        if (!grown) {
            free(item);
            free(encoded);
            return NULL;
        }

        encoded = grown;
        memcpy(encoded + used, item, item_len + 1);
        used += item_len;
        free(item);
    }

    return encoded;
}

string resp_encode(OutgoingMessage *msg) {

    switch (msg->category) {
        case RESP_SIMPLE:           return encode_simple(msg);
        case RESP_BULK:             return encode_bulk(msg);
        case RESP_AGGREGATE:        return encode_aggregate(msg);
        default:                    return NULL;
    }
}