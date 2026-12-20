#ifndef MESSAGE_H
#define MESSAGE_H

#include <sys/socket.h>

#define MESSAGE_QUEUE_CAP 1024

// typedef struct {
//     char *name;
//     char *value;
// } Message;
//

typedef int Message;

typedef struct {
    Message msgs[MESSAGE_QUEUE_CAP];
    int count;
    int head;
    int tail;
} MessageQueue;

void queue_push(MessageQueue *q, Message msg);
Message *queue_pop(MessageQueue *q);

#endif
