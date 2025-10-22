#include "server.h"




void tp_submit(thread_pool_t *tp, http_server_t *server, int client_fd) {
    tp_job_t *job = malloc(sizeof(*job));
    if (!job) return;                 // out‑of‑memory – drop the connection
    job->client_fd = client_fd;
    job->server = server;
    job->next = NULL;

    pthread_mutex_lock(&tp->mtx);
    if (tp->tail) tp->tail->next = job;
    else        tp->head = job;
    tp->tail = job;
    pthread_cond_signal(&tp->cv);     // wake a sleeping worker
    pthread_mutex_unlock(&tp->mtx);
}

void tp_destroy(thread_pool_t *tp) {
    pthread_mutex_lock(&tp->mtx);
    tp->stop = 1;
    pthread_cond_broadcast(&tp->cv);
    pthread_mutex_unlock(&tp->mtx);

    for (size_t i = 0; i < tp->n_threads; ++i)
        pthread_join(tp->threads[i], NULL);

    /* clean remaining jobs (if any) */
    while (tp->head) {
        tp_job_t *tmp = tp->head;
        tp->head = tmp->next;
        close(tmp->client_fd);
        free(tmp);
    }

    pthread_mutex_destroy(&tp->mtx);
    pthread_cond_destroy(&tp->cv);
    free(tp->threads);
}

u8 init_http_server(http_server_t *server, const config_t *config) {

    server->config = *config;
    server->router_table.count = 0;    
    server->tcp_server.socket_fd = 0;

    return TRUE;
}

u8 add_route(http_server_t *server, http_method_e method, const char *path, http_handler_t handler) {
    INFO("==== add_route: %s | %s ===", MethodNames[method], path);
    if(server->router_table.count < MAX_ROUTES){
        server->router_table.routes[server->router_table.count].method = method;
        strcpy(server->router_table.routes[server->router_table.count].path, path);
        server->router_table.routes[server->router_table.count].handler = handler;
        return ++server->router_table.count;
    }

    return server->router_table.count;
}

u8 start_http_server(http_server_t *server) {
    
    INFO("==== starting http server on port: %d ====", server->config.port);
    
    tcp_server_status_e status = bind_tcp_port(&server->tcp_server, server->config.port);

    if(status != SERVER_OK){
        ERROR("server init failed\n");
        exit(EXIT_FAILURE);
    }

    server->running = TRUE;

    return TRUE;
}

void stop_http_server(http_server_t *server) {
    WARN("==== shutting down http server ====");
    close(server->tcp_server.socket_fd);

    server->running = FALSE;
}


u8 handle_request(router_table_t *router_table, http_request_t *req, http_response_t *res) {
    INFO("=== handling request ===");

    DEBUG("router method: %d", router_table->routes[router_table->count].method);
    DEBUG("router method: %zu", router_table->routes[router_table->count].handler);

    //kv_t *path_params = NULL;
    //kv_t *query_params = NULL;
    
    size_t path_len = safe_strlen(req->path);

    for(u8 i =0; i < router_table->count; i++){

        //parse_url(req, &router_table->routes[i].path); //, path_params, query_params);

        INFO("router path: %s -> request path: %s ", router_table->routes[i].path, req->path)
        INFO("router method: %d -> %d ", router_table->routes[i].method, req->method_e)

        u8 method_match = router_table->routes[i].method == req->method_e;
        INFO("method match: %d", method_match);
        if(!method_match) continue;
        
        u8 path_match = strcmp(router_table->routes[i].path, req->path) == 0;
        u8 path_includes = strstr(req->path, router_table->routes[i].path) != NULL ? TRUE : FALSE;
        u8 path_template_match = FALSE;
        u8 path_is_root = path_len <= 1;

        char *req_path = NULL;
        char *query_path = NULL;
        if (split_url(req->path, &req_path, &query_path) != 0) {
            return FALSE;                 /* allocation failure */
        }
        req->query_params = parse_query(query_path);
        DEBUG("parsed query");
        //kv_t *path_params = NULL;
        //kv_t *query_params = NULL;
        //get_query_params(req);

        if(strcmp(router_table->routes[i].path, "/") != 0){
            path_template_match = match_route(router_table->routes[i].path, req_path, req->path_params); // path_params
            DEBUG("match check complete");
        }
        //req->path_params = path_params;
        //kv_free(path_params);
        //free_kv_list(query_params);
        
        INFO("path match: %d", path_match);
        INFO("path includes: %d", path_includes);
        INFO("path template match: %d", path_template_match);
        INFO("path is root: %d", path_is_root);
        
        if(path_match || path_template_match || (path_includes && path_is_root)) {
            WARN("handler should be called")
            router_table->routes[i].handler(req, res);
            return TRUE;
        }

        if(req_path != NULL)
            free(req_path);
        if(query_path != NULL)
            free(query_path);

    }

    INFO("request handled...");

    return FALSE;
}

int handle_client(http_server_t *server, int client_fd, router_table_t *router_table) {
    INFO("=== handling client ===");
    http_request_t request = {0};

    if(read_http_request(client_fd, &request) != HTTP_PARSE_OK){
        ERROR("Failed to read or parse HTTP request.");
        close(client_fd);
        return -1;
    }

    //char sanitized_path[HTTP_MAX_ROUTE_PATH_LEN] = {0};
    //sanitize_path(&server->config, request.path, sanitized_path, sizeof(sanitized_path));

    INFO("HTTP request parsed successfully");
    INFO("method: %s path: %s protocol: %s | %s -> %d", request.method, request.path, request.protocol, MethodNames[request.method_e], request.method_e);
    INFO("Parsed HTTP Headers: ");
    print_headers(request.headers, request.header_count);

    // form a response
    http_response_t response;
    init_http_response(&response);
    INFO("Initialized HTTP response:");
    INFO("Status Code: %d", response.status_code);
    INFO("Reason: %s", response.reason_phrase);
    
    //DEBUG("Sanitized path: %s | %d", sanitized_path, strcmp(request.path, "/"));
    
    // serve file response
    if(!handle_request(router_table, &request, &response))
        serve_file(&server->config, &request.path, &response); //sanitized_path
    
    
    INFO("sending response");
    send_http_response(client_fd, &response);

    DEBUG("cleaning up request");

    free_http_request(&request);
    
    INFO("request complete");

    return 0;
}

static void *worker(void *arg) {

    worker_args_t *wargs = (worker_args_t *)arg;

    thread_pool_t *tp = wargs->tp;

    while(g_is_running) {
        // wait for job
        pthread_mutex_lock(&tp->mtx);
        while (!tp->head && !tp->stop)
            pthread_cond_wait(&tp->cv, &tp->mtx);

        if (tp->stop && !tp->head) {
            pthread_mutex_unlock(&tp->mtx);
            break;  // exit thread
        }

        tp_job_t *job = tp->head;
        tp->head = job->next;
        if (!tp->head) tp->tail = NULL;
        pthread_mutex_unlock(&tp->mtx);

        //router_table_t rt = *job->rt;
        // handle client
        // int fd = job->client_fd;
        // free(job);

        // track request time
        clock_t t;
        t = clock();

        if(handle_client(job->server, job->client_fd, &job->server->router_table) != 0){
            WARN("Whoopsie, had an error handling the client.")
        }

        t = clock() - t;
        f64 ns_time = ((f64) (t));
        f64 ms_time = ns_time / CLOCKS_PER_MS;
        WARN("request time in ms: %f | ns: %f", ms_time,  ns_time);

        close(job->client_fd);
        free(job);
    }

    return NULL;
}

int tp_init(thread_pool_t *tp, size_t n_threads, worker_args_t *wargs) {
    tp->head = tp->tail = NULL;
    tp->stop = 0;
    tp->n_threads = n_threads;
    tp->threads = calloc(n_threads, sizeof(pthread_t));
    if (!tp->threads) return -1;

    pthread_mutex_init(&tp->mtx, NULL);
    pthread_cond_init(&tp->cv, NULL);

    for (size_t i = 0; i < n_threads; ++i) {
        if (pthread_create(&tp->threads[i], NULL, worker, (void *)wargs) != 0) {
            tp_destroy(tp);
            return -1;
        }
    }
    return 0;
}

u8 run_http_server(thread_pool_t *tp, http_server_t *server, const atomic_bool *is_running){
    INFO("=== running HTTP server");
    
    for(;;) {

        int client_fd = accept_client(server->tcp_server.socket_fd);
        if(client_fd == -1){
            ERROR("failed to accept client connection");
            close(server->tcp_server.socket_fd);
            exit(EXIT_FAILURE);
        }
        
        INFO("=== Client connected. ===");
        
        // submit a job to the thread pool
        tp_submit(tp, server, client_fd);

        // track request time
        // clock_t t;
        // t = clock();

        // if(handle_client(server, client_fd, &server->router_table) != 0){
        //     WARN("Whoopsie, had an error handling the client.")
        // }

        // t = clock() - t;
        // f64 ns_time = ((f64) (t));
        // f64 ms_time = ns_time / CLOCKS_PER_MS;
        // WARN("request time in ms: %f | ns: %f", ms_time,  ns_time);
        
        // close(client_fd);
        // if(!*is_running) break;
    }

    return TRUE;
}

