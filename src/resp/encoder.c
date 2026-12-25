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
    // type sig + crlf + blob size
    string encoded = malloc(1 + 2 + msg->data.blob.size + 1);

    string sig = type_signature(msg->type);

    if (!sig) {
        return "-INVALID_SIGNATURE\r\n";
    }

    strcat(encoded, sig);
    strcat(encoded, msg->data.blob.data);

    return to_line(encoded);
}

string encode_bulk(OutgoingMessage *msg) {
    // type sig + crlf + blob size
    string encoded = malloc(1 + 2 + msg->data.blob.size + 1);

    string sig = type_signature(msg->type);

    if (!sig) {
        return "-INVALID_SIGNATURE\r\n";
    }

    sprintf(encoded, "%s%d\r\n", sig, msg->data.blob.size);
    strcat(encoded, msg->data.blob.data);

    return to_line(encoded);
}

string encode_aggregate(OutgoingMessage *msg) {
    // type sig + crlf + blob size
    string encoded = malloc(1 + 2 + msg->data.blob.size + 1);

    string sig = type_signature(msg->type);

    if (!sig) {
        return "-INVALID_SIGNATURE\r\n";
    }

    sprintf(encoded, "%s%d\r\n", sig, msg->data.blob.size);

    for (int i = 0; i < msg->data.array.length; i++) {
        string item = resp_encode(&msg->data.array.items[i]);
        strcat(encoded, item);
    }

    return encoded;
}

string resp_encode(OutgoingMessage *msg) {

    switch (msg->category) {
        case RESP_SIMPLE:           return encode_simple(msg);
        case RESP_BULK:             return encode_bulk(msg);
        case RESP_AGGREGATE:        return encode_aggregate(msg);
    }

    // invalid message category
    return NULL;
}