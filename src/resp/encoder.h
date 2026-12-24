#ifndef RESP_ENCODER_H
#define RESP_ENCODER_H

#include "../utils/string.h"
#include "types.h"

string type_signature(RespDataType type);

string to_line(string str);

string resp_encode(RespMessage *msg);

string encode_simple(RespMessage *msg);
string encode_bulk(RespMessage *msg);
string encode_aggregate(RespMessage *msg);

string resp_encode(RespMessage *msg);

#endif
