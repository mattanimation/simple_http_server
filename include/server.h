#ifndef SD_SERVER_H
#define SD_SERVER_H

#include "tcp.h"
#include "http.h"
#include "config.h"

#define MAX_ROUTES 128
#define HTTP_MAX_ROUTE_PATH_LEN 256

typedef void (*http_handler_t)(http_request_t *req, http_response_t *res);

typedef struct {
    http_method_e method;
    char path[HTTP_MAX_ROUTE_PATH_LEN];
    http_handler_t handler;
} Route;

typedef struct {
    Route routes[MAX_ROUTES];
    u8 count;
} router_table_t;

typedef struct {
    tcp_server_t tcp_server;
    config_t config;
    router_table_t router_table;
    u8 running;
} http_server_t;

// THREAD POOL FOR SERVER

typedef struct tp_job_t {
    int client_fd;
    http_server_t *server;
    struct tp_job_t *next;
} tp_job_t;

typedef struct {
    tp_job_t *head;
    tp_job_t *tail;
    pthread_mutex_t mtx;
    pthread_cond_t cv;
    int stop;
    size_t n_threads;
    pthread_t *threads;
} thread_pool_t;

typedef struct {
    http_server_t *server;
    thread_pool_t *tp;
} worker_args_t;


int tp_init(thread_pool_t *tp, size_t n_threads, worker_args_t *wargs);
void tp_submit(thread_pool_t *tp, http_server_t *server, int client_fd);
void tp_destroy(thread_pool_t *tp);
// END THREAD POOL FOR SERVER


u8 init_http_server(http_server_t *server, const config_t *config);
u8 add_route(http_server_t *server, http_method_e method, const char *path, http_handler_t handler);
u8 start_http_server(http_server_t *server);
u8 run_http_server(thread_pool_t *tp, http_server_t *server, const atomic_bool *is_running);
void stop_http_server(http_server_t *server);



#endif // SERVER_H
