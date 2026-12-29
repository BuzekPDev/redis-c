#include "commands/command.h"
#include "server.h"
#include "commands/init.h"
#include "events.h"
#include "resp/decoder.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "time.h"


Server server;

int start_server() {
    init_commands();
};

int stop_server() {

};

Client create_client(RedevConnection *connection) {
    string *reqbuff = malloc(sizeof *reqbuff);
    reqbuff->value = calloc(513, 1);
    reqbuff->len = 0;

    return (Client) {
        .registered_at = now_ms(),
        .connection = connection,
        .reqbuff = reqbuff,
        .resbuff = calloc(1, sizeof(string)),
        .argv = malloc(sizeof(Arguments)),
        .cmd = malloc(sizeof(Command))
    };
};

int register_client(RedevConnection *connection) {
    server.clientv[server.clientc++] = create_client(connection);

    return 1;
};

int remove_client(Client *c) {
    return 0;
};

int fill_client_buffers(Client *c) {
    ssize_t bytes_read = recv(
        c->connection->fd,
        c->reqbuff->value,
        512,
        0
    );

    c->reqbuff->len = bytes_read;

    if (bytes_read == 0) {
        // Client closed the connection cleanly
        close(c->connection->fd);
        return 0;
    }

    return 1;
};

int set_client_argv(Client *c, Arguments *argv) {
    if ((int)argv->len <= -1) {
        return 0;
    }

    if (c->argv->len > 0) {
        return 0;
    }

    c->argv = argv;

    return 1;
}

int parse_request_payload(Client *c) {

    Arguments *argv = malloc(sizeof(Arguments));

    *argv = resp_decode(c->reqbuff);

    if (argv->len > 0 && set_client_argv(c, argv)) {
        return 1;
    }

    free(argv);
    return 1;
}

int flush_cmd_data(Client *c) {
    if (c->argv) {
        c->argv = NULL;
    }

    c->reqbuff->len = 0;
    c->reqbuff->value[0] = '\0';

    // free(c->resbuff->value);  // only if EVERY handler mallocs it
    c->resbuff->value[0] = '\0';
    c->resbuff->len = 0;

    return 1;
}

int respond(Client *c) {
    send(c->connection->fd, c->resbuff->value, c->resbuff->len, 0);

    return 1;
}

int process_cmd(Client *c) {
    parse_request_payload(c);

    *c->cmd = command(c->argv);


    *c->resbuff = c->cmd->handle(c->argv);

    print_client(c);

    respond(c);
    return 1;
};

/**
 * Handles the initial client setup
 */
int call(Client *c) {
    server.active_client = c;

    int buffers_filled = fill_client_buffers(c);

    if (!buffers_filled) {
        return 0;
    }

    process_cmd(c);

    flush_cmd_data(c);

    return 1;
};

// connection processing
int authorize_connection(int client_fd) {
    return 1;
};

int accept_connection(int client_fd) {
    // Client client = create_client();
};

int reject_connection(int client_fd);
int process_connection(int client_fd);