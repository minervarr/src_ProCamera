#include "logger.hh"

#include <cstdarg>
#include <cstdio>

static FILE* g_log_file = nullptr;

void init_logger(const char* file_path) {
    g_log_file = fopen(file_path, "w");
    if (g_log_file) {
        platform_log(LOG_LEVEL_INFO, "Logger", file_path);
    } else {
        platform_log(LOG_LEVEL_ERROR, "Logger", "Failed to open log file");
    }
}

void file_log(int level, const char* tag, const char* fmt, ...) {
    char line[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);

    platform_log(level, tag, line);
    if (g_log_file) {
        fprintf(g_log_file, "[%s] %s\n", tag, line);
        fflush(g_log_file);
    }
}
