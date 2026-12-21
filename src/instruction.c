#include "instruction.h"
#include "resp.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// AI GENERATED LOGIC ATM, WILL REFACTOR LATER WHEN I HAVE A BETTER IDEA ABOUT HOW IT SHOULD WORK

static bool msg_is_cmd(const RespMessage *msg, const char *cmd) {
    if (!msg) return false;
    if (msg->type != RESP_SSTRING && msg->type != RESP_BSTRING) return false;

    const char *val = msg->as.string.value;
    if (!val) return false;

    size_t len = strlen(cmd);
    if (msg->type == RESP_BSTRING && msg->as.string.length >= 0 &&
        (size_t)msg->as.string.length != len) {
        return false;
    }

    for (size_t i = 0; i < len; i++) {
        char a = val[i];
        char b = cmd[i];
        if (a == '\0') return false;
        if (a >= 'a' && a <= 'z') a = (char)(a - 'a' + 'A');
        if (b >= 'a' && b <= 'z') b = (char)(b - 'a' + 'A');
        if (a != b) return false;
    }

    return msg->type == RESP_BSTRING || val[len] == '\0';
}

static char *dup_literal(const char *s) {
    size_t n = strlen(s) + 1;
    char *copy = malloc(n);
    if (copy) memcpy(copy, s, n);
    return copy;
}

RespInstructionType match_instruction(RespExecutionState *state) {
    if (!state) return RESP_INVALID_INSTR;

    RespMessage *msg = &state->current_msg;

    if (msg->type == RESP_SSTRING || msg->type == RESP_BSTRING) {
        if (msg_is_cmd(msg, "PING")) return RESP_INSTR_PING;
        if (msg_is_cmd(msg, "ECHO")) return RESP_INSTR_ECHO;
        return RESP_INVALID_INSTR;
    }

    if (msg->type == RESP_ARRAY) {
        int count = msg->as.array.count;
        RespMessage *items = msg->as.array.items;
        if (count <= 0 || !items) return RESP_INVALID_INSTR;

        if (msg_is_cmd(&items[0], "PING")) {
            return (count == 1) ? RESP_INSTR_PING : RESP_INVALID_INSTR;
        }

        if (msg_is_cmd(&items[0], "ECHO")) {
            if (count != 2) return RESP_INVALID_INSTR;
            state->current_msg = items[1]; // safe: bounds-checked
            return RESP_INSTR_ECHO;
        }
    }

    return RESP_INVALID_INSTR;
}

char *ping(RespExecutionState *state) {
    (void)state;
    return dup_literal("+PONG\r\n");
}

char *echo(RespExecutionState *state) {
    if (!state) return dup_literal("-ERR internal error\r\n");
    char *encoded = resp_encode(&state->current_msg);
    if (!encoded) return dup_literal("-ERR encode failed\r\n");
    return encoded;
}

char *handle_instruction(RespExecutionState *state) {
    if (!state) return dup_literal("-ERR internal error\r\n");

    switch (match_instruction(state)) {
        case RESP_INSTR_PING: return ping(state);
        case RESP_INSTR_ECHO: return echo(state);
        default:              return dup_literal("-ERR unknown or malformed command\r\n");
    }
}

char *resp_execute(RespMessage *msg) {
    if (!msg) return dup_literal("-ERR null message\r\n");

    RespExecutionState state = {
        .current_msg = *msg,
        .response = ""
    };

    return handle_instruction(&state);
}