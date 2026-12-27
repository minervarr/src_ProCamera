#pragma once

enum LogLevel { LOG_LEVEL_DEBUG = 0, LOG_LEVEL_INFO = 1, LOG_LEVEL_ERROR = 2 };

void init_logger(const char* file_path);
void file_log(int level, const char* tag, const char* fmt, ...);

// The platform seam: sends one formatted line to the system log. Defined by each platform repository.
void platform_log(int level, const char* tag, const char* message);

#ifndef LOG_TAG
#define LOG_TAG "App"
#endif

#define LOGI(...) file_log(LOG_LEVEL_INFO,  LOG_TAG, __VA_ARGS__)
#define LOGE(...) file_log(LOG_LEVEL_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGD(...) file_log(LOG_LEVEL_DEBUG, LOG_TAG, __VA_ARGS__)
