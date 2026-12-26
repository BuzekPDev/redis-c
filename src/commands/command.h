#ifndef COMMAND_H
#define COMMAND_H

#include <stddef.h>
#include "../resp/decoder.h"

/**
 * A command can
 * ----------------------
 * succeed
 * fail via non-existance
 * fail via syntax error
 * fail during execution
 * be canceled (requested)
 * abort (unexpected)
 * time out
 */
typedef enum {
    CMD_OK,
    CMD_NOT_FOUND_ERR, CMD_SYNTAX_ERR, CMD_EXEC_ERR,
    CMD_CANCELLED, CMD_ABORTED, CMD_TIMEOUT_ERR
} RedisCommandCallStatus;

typedef string CommandHandler(Arguments *args);

typedef struct {
    string name;
    int arity;
    CommandHandler *handle;
} CommandDefinition;

typedef struct {
    string name;
    Arguments *args;
    CommandHandler *handle;
} Command;

Command *find_cmd(Arguments *argv);
bool define_command(char *name, int arity, CommandHandler handle);


#endif
