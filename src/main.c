#include "resp/encoder.h"
#include "resp/decoder.h"
#include "commands/command-types.h"
#include "commands/command.h"
#include "events.h"
#include "resp/resp-types.h"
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
#include "commands/debug.h"
#include "commands/init.h"

void disable_output_buffering() {
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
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

    printf("\n\nINPUT:\n%s\n\n", buff);

    Input input = resp_input(buff);
    IncomingMessage incoming = decode_incoming(&input);

    // if (msg.type == RESP_ARRAY) {
    //     print_array(&msg);
    // } else {
    //     print_string(&msg);
    // }
    //
    Command cmd = command(&incoming);

    print_cmd(&cmd);
    OutgoingMessage outgoing = cmd.def->handler(cmd.args);

    string response = resp_encode(&outgoing);

    printf("\n\nResponse: \n%s\n\n", response);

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
  init_commands();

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

  close(server_id);

  return 0;
}
