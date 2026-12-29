#include "events.h"
#include "server.h"
#include "tcp.h"
#include <asm-generic/errno.h>
#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <sys/epoll.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include "commands/init.h"
#include "utils/string.h"

void disable_output_buffering() {
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
}

int handleClient(RedevConnection *conn) {
    Client client = create_client(conn);

    call(&client);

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

  start_server();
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

  close(server_fd);

  return 0;
}
