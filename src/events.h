#ifndef EVENTS_H
#define EVENTS_H

/** Redev = Redis Events */

#include <sys/epoll.h>
struct RedevConnection;
typedef int RedevHandler(struct RedevConnection *conn);

typedef struct RedevConnection {
  int fd;
  RedevHandler *handle;
  int should_delete;
} RedevConnection;

int redev_create();

int redev_poll();

int redev_register(int fd, struct epoll_event *event);
int redev_unregister(int fd);

struct epoll_event create_redev_connection(
    int fd,
    RedevHandler *handler,
    int flags
);


#endif
