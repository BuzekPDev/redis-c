#ifndef COMMAND_TYPES_H
#define COMMAND_TYPES_H

#include "../resp/resp-types.h"
#include "../utils/string.h"
#include "../resp/resp-types.h"
#include <stdint.h>
#include <math.h>
#include <stdint.h>

typedef enum {
    SYNTAX_ERR,
    STRING_CMD,
    CONNECTION_CMD
} CommandType;

typedef enum {
    PING,
    ECHO
} CommandName;

typedef enum {
    RARG_BYTES,
    RARG_SUBCOMMAND,
    RARG_ONEOF
} ArgumentType;

typedef struct Argument Argument;

typedef OutgoingMessage CommandHandler(Argument *arguments);

typedef struct {
    CommandType type;
    string name;
    int arity;
    Argument *arguments;
    CommandHandler *handler;
} CommandDefinition;

typedef struct Command {
    CommandDefinition *def;
    Argument *args;
    int arg_count; // how many present args (in case of arity only being min)
} Command;

typedef struct {
    int count;
    Argument *options;
} OneOf;

typedef struct Argument {
    ArgumentType type;
    union {
        string raw;
        OneOf one_of;
    } value;
} Argument;

void resp_execute(IncomingMessage *msg);

#endif
