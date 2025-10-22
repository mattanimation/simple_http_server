#include "main.h"
#include "config.h"
#include "http.h"
#include "server.h"
#include "handlers.h"


void sigint_handler(int signum) {
    WARN("Received SIGINT signal: %d \n", signum);
    //g_is_running = FALSE;
    atomic_store_explicit(&g_is_running, FALSE, memory_order_relaxed);
}

static void setup_sigint_handler(void)
{
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    // no SA_RESTART – we want syscalls to be interruptible so the program can quit promptly
    sa.sa_flags = 0;
    
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
}


int main(int argc, char **argv) {

    // Set up the signal handler for SIGINT
    setup_sigint_handler();

    thread_pool_t tp;

    config_t config = {0};
    load_config(&config, argc, argv);

    http_server_t http_server = {0};
    if(init_http_server(&http_server, &config) == FALSE){
        WARN("Failed to init http server");
        exit(EXIT_FAILURE);
    }

    // add all routes
    add_route(&http_server, HTTP_METHOD_GET, "/", home_get_handler);
    add_route(&http_server, HTTP_METHOD_GET, "/hello/:id", hello_get_handler);
    add_route(&http_server, HTTP_METHOD_POST, "/hello", hello_post_handler);
    add_route(&http_server, HTTP_METHOD_PATCH, "/hello", hello_patch_handler);
    add_route(&http_server, HTTP_METHOD_DELETE, "/hello/:id", hello_delete_handler);
    //add_route(&http_server, HTTP_METHOD_OPTIONS, "/hello", hello_options_handler);
    //add_route(&http_server, HTTP_METHOD_TRACE, "/hello", hello_trace_handler);
    //add_route(&http_server, HTTP_METHOD_CONNECT, "/hello", hello_connect_handler);

        
    if(start_http_server(&http_server) == FALSE){
        WARN("Failed to start http server");
        exit(EXIT_FAILURE);
    }
    worker_args_t *wargs = malloc(sizeof(worker_args_t));
    if (!wargs) {
        perror("malloc of worker args");
        return 1;
    }
    wargs->tp = &tp;
    wargs->server = &http_server;
    
    if (tp_init(&tp, NUM_THREADS, wargs) != 0) {
        perror("Faild to init thread pool");
        free(wargs); // cleanup
        exit(EXIT_FAILURE);
    }

    run_http_server(&tp, &http_server, &g_is_running);

    stop_http_server(&http_server);
    tp_destroy(&tp);
    return 0;
}
