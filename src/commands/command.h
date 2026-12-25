#ifndef COMMAND_H
#define COMMAND_H

#include "command-types.h"
#include "../utils/string.h"
#include "../resp/resp-types.h"

void define_command(string name, CommandType type, int arity, Argument *arguments, CommandHandler *handler);

Argument one_of(Argument *options);
Argument subcommand(string subcommand);
Argument value(string value);

Command command(IncomingMessage *msg);

#endif
