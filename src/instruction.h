#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "resp.h"

typedef enum {
    RESP_INSTR_PING, RESP_INSTR_ECHO,

    RESP_INVALID_INSTR,
} RespInstructionType;

struct RespInstruction;
typedef void RespInstructionHandler(struct RespInstruction instr);

typedef struct RespInstruction {
    RespInstructionType type;
    RespInstructionHandler *handle;
} RespInstruction;

typedef struct {
    char *response;
    RespMessage current_msg;
} RespExecutionState;

RespInstructionType match_instruction(RespExecutionState *state);

char *handle_instruction(RespExecutionState *state);
char *ping(RespExecutionState *state);
char *echo(RespExecutionState *state);
char *handle_instruction(RespExecutionState *state);
char *resp_execute(RespMessage *msg);

#endif
