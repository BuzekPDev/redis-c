#include "tcp.h"
#include "message.h"
#include <asm-generic/socket.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int reuse_socket_address(int server_fd) {
    int reuse = 1;

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
		printf("SO_REUSEADDR failed: %s \n", strerror(errno));
		return 1;
	}

    return 0;
}

int bind_socket_address(int server_fd, struct sockaddr *server_address) {
   	if (bind(server_fd, server_address, sizeof(*server_address)) != 0) {
		printf("Bind failed: %s \n", strerror(errno));
		return 1;
	}

    return 0;
}

int tcp_open(struct sockaddr *server_address, int max_connections) {
   	int server_fd = socket(AF_INET, SOCK_STREAM, 0);

   	if (server_fd == -1) {
		printf("Socket creation failed: %s...\n", strerror(errno));
		return -1;
	}

    if (reuse_socket_address(server_fd)) {
	    return -1;
	}

    if (bind_socket_address(server_fd, server_address)) {
        return -1;
    }

    if (listen(server_fd, max_connections) != 0) {
		printf("Listen failed: %s \n", strerror(errno));
		return -1;
	}

    return server_fd;
}

int tcp_poll(int server_fd, struct msgqueue *queue) {

}


int tcp_accept(int server_fd, struct sockaddr *client_address, socklen_t client_address_length) {
    int client_fd = accept(server_fd, client_address, &client_address_length);

    if (client_fd == -1) {
        printf("Accept failed: %s \n", strerror(errno));
        return -1;
    }

    return client_fd;
}

int tcp_send(int client_fd, const char *response) {
    if (send(client_fd, response, strlen(response), 0) == -1) {
        printf("Send failed: %s \n", strerror(errno));
        return 1;
    }

    return 0;
}