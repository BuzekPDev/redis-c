#ifndef COMMAND_H
#define COMMAND_H

#include <stddef.h>
#include "../resp/decoder.h"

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

Command command(Arguments *args);

#endif
