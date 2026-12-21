#include "events.h"
#include <asm-generic/errno-base.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/epoll.h>

// one-loop max events
#define OL_MAX_EV 64

int epfd = -1;
struct epoll_event events[OL_MAX_EV];

int redev_create() {
    epfd = epoll_create1(EPOLL_CLOEXEC);

    return epfd;
}

int redev_register(int fd, struct epoll_event *event) {
    int status = epoll_ctl(
        epfd,
        EPOLL_CTL_ADD,
        fd,
        event
    );

    if (status == -1) {

        char *msg;

        switch (errno) {
            case EBADF: msg = "Descriptor invalid"; break;
            case EEXIST: msg = "Already registered"; break;
            case EINVAL: msg = "Invalid event type"; break;
            default: msg = "Unknown error"; break;
        }

        printf("Redis event registration failed: %s\n", msg);

        return 1;
    }

    printf("Registered successfully\n");
    return 0;
}

int redev_poll() {
    while (1) {
        int evcount = epoll_wait(
            epfd,
            events,
            OL_MAX_EV,
            -1
        );

        printf("Wow\n");

        for (int i = 0; i < evcount; i++) {
            RedevConnection *redevConn = events[i].data.ptr;
            redevConn->handle(redevConn);

            if (redevConn->should_delete) {
                epoll_ctl(
                    epfd,
                    EPOLL_CTL_DEL,
                    redevConn->fd,
                    &events[i]
                );

                free(redevConn);
            }
        }
    }
}

struct epoll_event create_redev_connection(
    int fd,
    RedevHandler *handler,
    int flags
) {
    struct epoll_event event = {0};
    RedevConnection *conn = malloc(sizeof(RedevConnection));

    conn->fd = fd;
    conn->handle = handler;
    conn->should_delete = 0;

    event.data.ptr = conn;
    event.events = flags;

    return event;
}