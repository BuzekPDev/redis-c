#include "command-types.h"
#include "command.h"
#include "connection.h"

OutgoingMessage ping(Argument *arguments) {
    return (OutgoingMessage) {
        .category = RESP_SIMPLE,
        .type = RESP_SIMPLE_STRING,
        .data.blob = {
            .data = "PONG",
            .size = 4
        }
    };
}

OutgoingMessage echo(Argument *arguments) {
    string arg = arguments->value.raw;

    return (OutgoingMessage) {
        .category = RESP_BULK,
        .type = RESP_BULK_STRING,
        .data.blob = {
            .data = arg,
            .size = strlen(arg)
        }
    };
}

void init_connection_commands() {
    define_command("PING", CONNECTION_CMD, 0, NULL, ping);
    define_command("ECHO", CONNECTION_CMD, 1, (Argument[1]) { value("value") }, echo);
}