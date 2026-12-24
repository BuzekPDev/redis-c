#ifndef RESP_ENCODER_H
#define RESP_ENCODER_H

#include "../utils/string.h"
#include "resp-types.h"

string type_signature(DataType type);

string to_line(string str);

string resp_encode(Message *msg);

string encode_simple(Message *msg);
string encode_bulk(Message *msg);
string encode_aggregate(Message *msg);

string resp_encode(Message *msg);

#endif
