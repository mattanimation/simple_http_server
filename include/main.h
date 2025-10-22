#ifndef SD_MAIN_H
#define SD_MAIN_H

#define _POSIX_C_SOURCE 200809L   // for sigaction, pthread_*
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <stdatomic.h>
#include <arpa/inet.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <stdarg.h>
#include <pthread.h>
#include <ctype.h>
#include <time.h>

#include "defines.h"
#include "logger.h"
#include "utils.h"

// global exit watcher
static atomic_bool g_is_running = ATOMIC_VAR_INIT(TRUE);


#endif //MAIN_H
