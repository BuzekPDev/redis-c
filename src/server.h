#ifndef SERVER_H
#define SERVER_H

#include "commands/command.h"
#include "events.h"
#include "resp/decoder.h"
#include <time.h>

struct RedevConnection;

typedef struct {
    /**
     * Incrementing connection id
     */
    int id;

    /** The underlying socket connection */
    RedevConnection *connection;

    time_t connection_started_at;
    time_t connection_ended_at;

    /** Argument vec */
    Arguments *argv;

    /** Current argument being run */
    Command cmd;

    /** request buffer */
    string reqbuff;

    /** response buffer */
    string resbuff;
} Client;

Client create_client();

#endif
