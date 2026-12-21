#include "instruction.h"
#include "resp.h"
#include <string.h>

RespInstructions match_instruction(RespMessage *msg) {
    if (msg->type == RESP_SSTRING) {
        if (strcmp(msg->as.string.value, "PING")) {
            return RESP_INSTR_PING;
        }
    }

    if (msg->type == RESP_ARRAY) {
        if (msg->as.array.count <= 0) return -1;
        if (strcmp(msg->as.array.items[0].as.string.value, "ECHO")) {
            return RESP_INSTR_ECHO;
        };
    }

    return -1;
};

char *ping(RespMessage *msg) {
    return "+PONG\r\n";
};

char *echo(RespMessage *msg) {
    return resp_encode(&msg->as.array.items[1]);
};

char *handle_instruction(RespMessage *msg) {
    switch (msg->type) {
        case RESP_INSTR_PING:           return ping(msg);
        case RESP_INSTR_ECHO:           return echo(msg);
        default:                        break;
    }

    return "+ERR\r\n";
}