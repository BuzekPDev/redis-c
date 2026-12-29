#ifndef SERVER_H
#define SERVER_H

#include "commands/command.h"
#include "events.h"
#include "resp/decoder.h"
#include <stddef.h>
#include <time.h>
#include "sentinel.h"
#include "time.h"

#define MAX_CONCURRENT_CLIENTS 512

typedef struct Client Client;
typedef struct Server Server;

typedef struct Client {
    /** The underlying socket connection */
    RedevConnection *connection;

    time_t registered_at;
    time_t removed_at;

    // permissions
    // ...

    /** Argument vec */
    Arguments *argv;

    /** Current argument being run */
    Command *cmd;

    /** request buffer */
    string *reqbuff;
    /** response buffer */
    string *resbuff;
} Client;

typedef struct Server {
    int fd;

    Client clientv[MAX_CONCURRENT_CLIENTS];
    size_t clientc;

    Client *active_client;
} Server;

int start_server();
int stop_server();

// client setup
Client create_client(RedevConnection *connection);
int register_client(RedevConnection *connection);
int remove_client(Client *c);

// command processing
int before_cmd(Client *c);
int process_cmd(Client *c);
int after_cmd(Client *c);
int call(Client *c);

// connection processing
// int authorize_connection(int client_fd);
// int accept_connection(int client_fd);
// int reject_connection(int client_fd);
// int process_connection(int client_fd);

#endif
