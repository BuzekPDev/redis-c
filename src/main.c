#include <errno.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "tcp.h"

void disable_output_buffering() {
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
}

int main() {
  disable_output_buffering();

  // You can use print statements as follows for debugging, they'll be visible
  // when running tests.
  printf("Logs from your program will appear here!\n");

  int server_fd, client_addr_len;
  struct sockaddr_in client_addr;

  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors

  struct sockaddr_in server_address = {
      .sin_family = AF_INET,
      .sin_port = htons(6379),
      .sin_addr = {htonl(INADDR_ANY)},
  };

  int connection_backlog = 5;

  server_fd = tcp_open(
      (struct sockaddr*) &server_address,
      connection_backlog
  );

  if (server_fd == -1) {
      return 1;
  }

  printf("Waiting for a client to connect...\n");
  client_addr_len = sizeof(client_addr);

  int client_fd = tcp_accept(server_fd, (struct sockaddr *) &client_addr, client_addr_len);

  if (client_fd == -1) {
    return 1;
  }

  const char *response = "+PONG\r\n";

  tcp_send(client_fd, response);

  close(server_fd);

  return 0;
}
