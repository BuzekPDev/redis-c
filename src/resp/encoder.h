#ifndef RESP_ENCODER_H
#define RESP_ENCODER_H

#include "../utils/string.h"
#include "resp-types.h"

string type_signature(DataType type);

string to_line(string str);

string resp_encode(OutgoingMessage *msg);

string encode_simple(OutgoingMessage *msg);
string encode_bulk(OutgoingMessage *msg);
string encode_aggregate(OutgoingMessage *msg);

string resp_encode(OutgoingMessage *msg);

#endif
