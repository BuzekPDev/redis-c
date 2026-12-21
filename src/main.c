#include "events.h"
#include "resp.h"
#include "instruction.h"
#include "tcp.h"
#include <asm-generic/errno.h>
#include <asm-generic/socket.h>
#include <errno.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

void disable_output_buffering() {
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
}

void print_string(RespMessage *msg) {
    printf(
        "Message\n  .type: \"%d\"\n  .status: \"%d\"\n  .as\n   .string\n    .value: \"%s\"\n    .length: %d\n",
        msg->type,
        msg->status,
        msg->as.string.value,
        msg->as.string.length
    );
}

void print_array(RespMessage *msg) {
    printf("Message\n  .type: \"%d\"\n  .as\n   .array\n    .items: [\n", msg->type);
    for (int i = 0; i < msg->as.array.count; i++) {
        printf("    ");
        print_string(&msg->as.array.items[i]);
    }
    printf("    ]\n");
    printf("    .count: %d\n", msg->as.array.count);
    printf("    .status: %d\n", msg->status);
}

int handleClient(RedevConnection *conn) {
    char buff[256];
    int bufflen = 0;
    ssize_t bytes_read = recv(conn->fd, buff, sizeof(buff) - 1, 0);

    if (bytes_read == 0) {
        // Client closed the connection cleanly
        close(conn->fd);
        conn->should_delete = 1;
        return 0;
    }
    if (bytes_read < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return 0; // Nothing to read right now
        }
        perror("recv");
        close(conn->fd);
        conn->should_delete = 1;
        return -1;
    }

    buff[bytes_read] = '\0';

    ParseState state = {
        .str = buff,
        .cursor = 0
    };

    RespMessage msg = resp_decode(&state);

    // if (msg.type == RESP_ARRAY) {
    //     print_array(&msg);
    // } else {
    //     print_string(&msg);
    // }

    char *response = resp_execute(&msg);

    // printf("%s", response);

    send(conn->fd, response, strlen(response), 0);

    // shutdown(conn->fd, SHUT_WR);
    // close(conn->fd);

    // conn->should_delete = 1;

    return 0;
}

int handleServer(RedevConnection *conn) {
    int client_fd = accept(
        conn->fd,
        NULL,
        NULL
        // SOCK_NONBLOCK | SOCK_CLOEXEC
    );

    if (client_fd == -1) {
        printf("Client connection failed\n");
        return 1;
    }

    struct epoll_event event = create_redev_connection(
        client_fd,
        handleClient,
        EPOLLIN
    );

    redev_register(client_fd, &event);

    printf("Client connected successfully\n");

    return 0;
}

int main() {
  disable_output_buffering();

  // You can use print statements as follows for debugging, they'll be visible
  // when running tests.
  printf("Logs from your program will appear here!\n");

  int server_fd, client_addr_len, client_fd;
  struct sockaddr_in client_addr;

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors

  struct sockaddr_in server_address = {
      .sin_family = AF_INET,
      .sin_port = htons(6379),
      .sin_addr = {htonl(INADDR_ANY)},
  };

  int connection_backlog = 5;

  server_fd = tcp_open((struct sockaddr *)&server_address, connection_backlog);

  if (server_fd == -1) {
    return 1;
  }

  printf("Waiting for a client to connect...\n");
  client_addr_len = sizeof(client_addr);

  struct timeval timeout;

  redev_create();

  struct epoll_event event = create_redev_connection(
      server_fd,
      handleServer,
      EPOLLIN
  );

  redev_register(server_fd, &event);

  redev_poll();

  /**
   * Fill max connection count
   */
  // int connections[FD_SETSIZE];
  // for (int i = 0; i < FD_SETSIZE; i++) {
  //     connections[i] = -1;
  // }

  // while (1) {
  //     fd_set set;
  //     FD_ZERO(&set);           /* clear the set */
  //     FD_SET(server_fd, &set); /* add our file descriptor to the set */
  //     int max_fd = server_fd;

  //     timeout.tv_sec = 30;
  //     timeout.tv_usec = 0;

  //     for (int i = 0; i < FD_SETSIZE; i++) {
  //         int connection = connections[i];
  //         if (connection != -1) {
  //             FD_SET(connection, &set);
  //             if (connection > max_fd) {
  //                 max_fd = connection;
  //             }
  //         }
  //     }



  //   int rv = select(max_fd+1, &set, NULL, NULL, &timeout);

  //   if (rv == -1) {
  //     printf("Error occured");
  //     perror("select");
  //     return 1;
  //   } else if (rv == 0) {
  //     printf("TCP Connection timed out");
  //     continue;
  //   }

  //   if (FD_ISSET(server_fd, &set)) {
  //     client_fd = tcp_accept(server_fd, (struct sockaddr *)&client_addr,
  //                            client_addr_len);

  //     if (client_fd == -1) {
  //       return 1;
  //     }

  //     // Save the new client into the first available slot
  //     for (int i = 0; i < FD_SETSIZE; i++) {
  //       if (connections[i] == -1) {
  //           connections[i] = client_fd;
  //           break;
  //       }
  //     }
  //   }

  //   int fd;

  //   for (int i = 0; i < FD_SETSIZE; i++) {
  //       fd = connections[i];
  //       if (fd == -1 || FD_ISSET(fd, &set) == 0) continue;
  //       char *buffer[1024];

  //       ssize_t bytes_read = recv(fd, buffer, sizeof(buffer) - 1, 0);
  //       tcp_send(fd, response);
  //   }
  // }

  // close(server_fd);

  return 0;
}
