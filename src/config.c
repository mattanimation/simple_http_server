#include "config.h"

void load_config(config_t *config, int argc, char **argv) {

    INFO("==== configuring http server ====");
    
    config->port = DEFAULT_PORT;
    config->timeout_sec = DEFAULT_TIMEOUT_SECONDS;
    config->max_conn = DEFAULT_MAX_CONNECTIONS;
    strcpy(config->document_root, DEFAULT_ROOT_DIR);

    INFO("=== loading config === ");

    DEBUG("args count: %d | first value: %s \n", argc, argv[0]);
    
    if(argc >= 2){
        for(u8 i=1; i < argc; i++){
            DEBUG("ARGS: %d = %s", i, argv[i]);
            if(i == 1){
                DEBUG("Setting Port");
                u16 p = atoi(argv[i]);
                if(p <= 0 || p >= 65535){
                    WARN("Port arg not valid, using default port.");
                    p = DEFAULT_PORT;
                }
                config->port = p;
            }
            
        }
    }
    INFO("==== http server config complete ====");
}