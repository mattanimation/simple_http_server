#ifndef SD_TCP_H
#define SD_TCP_H

#include "main.h"

typedef enum {
    SERVER_OK,
    SERVER_SOCKET_ERROR,
    SERVER_BIND_ERROR,
    SERVER_LISTEN_ERROR,
    SERVER_ACCEPT_ERROR
} tcp_server_status_e;

typedef struct {
    int socket_fd;
    struct sockaddr_in address;
} tcp_server_t;


tcp_server_status_e bind_tcp_port(tcp_server_t *server, int port);

int accept_client(int server_fd);

#endif // TCP_H
