#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "resp.h"

typedef enum {
    RESP_INSTR_PING, RESP_INSTR_ECHO
} RespInstructions;

RespInstructions match_instruction(RespMessage *msg);

char *handle_instruction(RespMessage *msg);
char *ping(RespMessage *msg);
char *echo(RespMessage *msg);
char *handle_instruction(RespMessage *msg);
// char *ping(RespMessage *msg) {}

#endif
