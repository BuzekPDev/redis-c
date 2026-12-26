#include "server.h"


Client createClient() {
    return (Client) {
        .connection_started_at = time(NULL)
    };
}
