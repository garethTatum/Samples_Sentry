#ifndef UTILITY_LOG_H
#define UTILITY_LOG_H

#include <stdio.h>

#ifdef ENABLE_PRINTF
#define LOG(...) do { printf(__VA_ARGS__); } while (0)
#else
// Keep format checking without evaluating arguments or emitting output.
#define LOG(...) do { if (0) { printf(__VA_ARGS__); } } while (0)
#endif

#define LOG_ERROR(...) do { LOG("[ERROR] "); LOG(__VA_ARGS__); } while (0)
#define LOG_WARN(...)  do { LOG("[WARN] ");  LOG(__VA_ARGS__); } while (0)
#define LOG_DEBUG(...) do { LOG("[DEBUG] "); LOG(__VA_ARGS__); } while (0)
#define LOG_INFO(...)  do { LOG("[INFO] ");  LOG(__VA_ARGS__); } while (0)

#endif // UTILITY_LOG_H
