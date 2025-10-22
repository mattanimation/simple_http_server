#ifndef SD_CONFIG_H
#define SD_CONFIG_H

#include "main.h"

#define SERVER_ROOT_PATH_LEN 512
#define DEFAULT_PORT 8080
#define DEFAULT_MAX_CONNECTIONS 10
#define DEFAULT_TIMEOUT_SECONDS 4
#define DEFAULT_ROOT_DIR "./www"

typedef struct {
    u16 port;
    char document_root[SERVER_ROOT_PATH_LEN];
    u16 max_conn;
    u8 timeout_sec;
} config_t;

void load_config(config_t *config, int argc, char **argv);

#endif // CONFIG_H
