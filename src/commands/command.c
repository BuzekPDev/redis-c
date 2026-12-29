#include "command.h"
#include <stdio.h>
#include <string.h>

CommandDefinition commands[256];
size_t cmd_count = 0;

bool define_command(char *name, int arity, CommandHandler handle) {
    commands[cmd_count++] = (CommandDefinition) {
        .handle = handle,
        .arity = arity,
        .name = name
    };

    return true;
};

Command command(Arguments *args) {
    CommandDefinition *cmd;

    for (int i = 0; i < cmd_count; i++) {
        cmd = &commands[i];

        if (cmd == NULL) {
            continue;
        }

        if (strcmp(cmd->name.value, args->items[0].value) == 0) {
            return (Command) {
                .args = args,
                .name = cmd->name,
                .handle = cmd->handle
            };
        }
    }

    return (Command) {
        .name = "ERR",
    };
};