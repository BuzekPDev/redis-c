#include "command-types.h"
#include "command.h"

void init_string_commands();

OutgoingMessage set(Argument *arguments);
OutgoingMessage get(Argument *arguments);
