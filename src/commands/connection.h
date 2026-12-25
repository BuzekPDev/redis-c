

#include "command-types.h"
#include "command.h"

void init_connection_commands();

OutgoingMessage ping(Argument *arguments);
OutgoingMessage echo(Argument *arguments);
