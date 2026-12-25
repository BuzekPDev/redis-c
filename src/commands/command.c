#include "command.h"
#include "command-types.h"
#include <stdio.h>
#include <string.h>

CommandDefinition commands[4];
int command_count = 0;

void define_command(string name, CommandType type, int arity, Argument *arguments, CommandHandler *handler) {

    size_t count = arity < 0 ? (size_t)(-arity) : (size_t)arity;
    Argument *heap_args = NULL;

    if (count > 0 && arguments) {
        heap_args = malloc(count * sizeof *heap_args);

        if (heap_args) {
            memcpy(heap_args, arguments, count * sizeof *heap_args);
        }
    }

     commands[command_count++] = (CommandDefinition) {
        .type = type,
        .name = name,
        .arity = arity,
        .arguments = heap_args,
        .handler = handler
    };
};

Argument one_of(Argument *options) {
    return (Argument) {
        .type = RARG_ONEOF,
        .value.one_of = {
            .count = sizeof(*options) / sizeof(options[0]),
            .options = options
        }
    };
};

Argument subcommand(string subcommand) {
    return (Argument) {
        .type = RARG_SUBCOMMAND,
        .value.raw = subcommand
    };
};

Argument value(string value) {
    return (Argument) {
        .type = RARG_BYTES,
        .value.raw = value
    };
};

Command err_cmd() {
    return (Command) {
        .arg_count = -1,
        .args = NULL,
        .def = NULL
    };
}

Command command(IncomingMessage *msg) {
    if (msg->length <= 0) {
        return err_cmd();
    }

    string name = msg->items[0].data;

    if (name == NULL) {
        return err_cmd();
    }

    // move ptr
    msg->items++;

    CommandDefinition *cmd = NULL;

    for (int i = 0; i < command_count; i++) {
        cmd = &commands[i];

        if (cmd == NULL) {
            return err_cmd();
        }

        if (strcmp(cmd->name, name) == 0) {
            break;
        }
    }

    Argument *args = malloc(sizeof(Argument) * msg->length - 1);

    for (int i = 0; i < msg->length - 1; i++) {
        args[i] = value(msg->items[i].data); //msg->items[i].data;
    }

    // TODO: validate arguments
    return (Command) {
        .def = cmd,
        .args = args,
        .arg_count = msg->length - 1
    };
};