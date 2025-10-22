#ifndef SD_LOGGER_H
#define SD_LOGGER_H


#define LOG_WARN_ENABLED 1
#define LOG_INFO_ENABLED 1
#define LOG_DEBUG_ENABLED 1
#define LOG_TRACE_ENABLED 1

typedef enum log_level {
    LOG_LEVEL_FATAL=0,
    LOG_LEVEL_ERROR=1,
    LOG_LEVEL_WARN=2,
    LOG_LEVEL_INFO=3,
    LOG_LEVEL_DEBUG=4,
    LOG_LEVEL_TRACE=5
}
log_level;

static const char * level_strings[6] = {"[FATAL]","[ERROR]","[WARN]","[INFO]","[DEBUG]","[TRACE]"};

// variadic log delcaration
// void log_output(log_level level, const char* message, ...);

#define LOGGING_MSG_LENGTH 32000

// variadic log implmentation
static void log_output(log_level level, const char* message, ...){
    //bool is_error = level < LOG_LEVEL_WARN;

    // statically allocate a 32k char limited buffer
    char out_message[LOGGING_MSG_LENGTH];
    memset(out_message, 0, sizeof(out_message));

    // format the original message, 
    __builtin_va_list arg_ptr;
    va_start(arg_ptr, message);
    vsnprintf(out_message, LOGGING_MSG_LENGTH, message, arg_ptr);
    va_end(arg_ptr);

    time_t now;
    time(&now);
    struct tm* timeinfo = localtime(&now);

    char out_message_full[LOGGING_MSG_LENGTH];
    sprintf(
        out_message_full,
        "%s[%02d:%02d:%02d]: %s\n",
        level_strings[level],
        timeinfo->tm_hour,
        timeinfo->tm_min,
        timeinfo->tm_sec,
        out_message
    );

    // FATAL,ERROR,WARN,INFO,DEBUG,TRACE
    const char* colour_strings[] = {"0;41", "1;31", "1;33", "1;32", "1;34", "1;30"};
    printf("\033[%sm%s\033[0m", colour_strings[level], out_message_full);

    //printf("%s", out_message_full);

}

// log fatal
#define FATAL(message, ...) log_output(LOG_LEVEL_FATAL, message, ##__VA_ARGS__);

#ifndef ERROR
#define ERROR(message, ...) log_output(LOG_LEVEL_ERROR, message, ##__VA_ARGS__);
#endif

#if LOG_WARN_ENABLED == 1
#define WARN(message, ...) log_output(LOG_LEVEL_WARN, message, ##__VA_ARGS__);
#else
// does nothing when LOG_x_ENABLED != 1
#define WARN(message, ...);
#endif

#if LOG_INFO_ENABLED == 1
#define INFO(message, ...) log_output(LOG_LEVEL_INFO, message, ##__VA_ARGS__);
#else
// does nothing when LOG_x_ENABLED != 1
#define INFO(message, ...);
#endif

#if LOG_DEBUG_ENABLED == 1
#define DEBUG(message, ...) log_output(LOG_LEVEL_DEBUG, message, ##__VA_ARGS__);
#else
// does nothing when LOG_x_ENABLED != 1
#define DEBUG(message, ...);
#endif

#if LOG_TRACE_ENABLED == 1
#define TRACE(message, ...) log_output(LOG_LEVEL_TRACE, message, ##__VA_ARGS__);
#else
// does nothing when LOG_x_ENABLED != 1
#define DTRACE(message, ...);
#endif


#endif // LOGGER_H
