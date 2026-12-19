#ifndef TCP_H
#define TCP_H

#include <sys/socket.h>

int reuse_socket_address(int server_fd);
int bind_socket_address(int server_fd, struct sockaddr *server_address);

int tcp_open(struct sockaddr *server_address, int max_connections);
int tcp_accept(int server_fd, struct sockaddr *client_address, socklen_t client_address_length);
int tcp_send(int server_fd, const char *response);
int tcp_close(int server_fd);

#endif
