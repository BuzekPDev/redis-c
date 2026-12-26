#ifndef CMD_CONNECTION
#define CMD_CONNECTION

#include "command.h"
#include <stdio.h>
#include "../utils/string.h"

string ping(Arguments *args) {
    return str("+PONG\r\n");
};

string echo(Arguments *args) {
    string sndarg = args->items[1];

    char *buff;

    int maxlen = snprintf(NULL, 0, "$%ld\r\n$%ld\r\n%s\r\n", args->len, sndarg.len, sndarg.value);

    buff = malloc(maxlen);
    snprintf(buff, maxlen, "$%ld\r\n%s\r\n", sndarg.len, sndarg.value);

    return str(buff);
};

void init_conn_cmd() {
    define_command("PING", 0, ping);
    define_command("ECHO", 1, echo);
}

#endif