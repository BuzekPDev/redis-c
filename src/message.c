#include "message.h"
#include <unistd.h>

void queue_push(MessageQueue *q, Message msg) {
    while (q->count == MESSAGE_QUEUE_CAP) {
        usleep(200000);
    }

    q->msgs[q->tail++] = msg;
    q->count++;
}

Message *queue_pop(MessageQueue *q) {
    if (!q->count) {
        return NULL;
    }

    q->count--;
    return &q->msgs[q->tail--];
}