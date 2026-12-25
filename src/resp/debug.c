#include "resp-types.h"
#include <stdio.h>

void print_incoming(IncomingMessage *msg) {
    printf("{\n");
    printf("  length: %d,\n", msg->length);
    msg->error
    ? printf("  error: \"%s\",\n", msg->error)
    : printf("  error: NULL,\n");
    printf("  items: [\n");

    for (int i = 0; i < msg->length; i++) {
    printf("    {\n");
    printf("      value: %s,\n", msg->items[i].data);
    printf("      lenght: %d\n", msg->items[i].size);
    printf("    }%c\n", i == msg->length -1 ? ' ' : ',');
    }

    printf("  ]\n");
    printf("}\n");
}

