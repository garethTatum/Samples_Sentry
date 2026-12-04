#ifndef  __UTILITY_LOG_H__
#define  __UTILITY_LOG_H__

#ifdef   __UTILITY_PRINTF_H__
#include <stdio.h>

#include <stdio.h>

#define LOG(...)       do { printf(__VA_ARGS__); } while (0)
#define LOG_ERROR(...) do { printf("[ERROR] "); printf(__VA_ARGS__); } while (0)
#define LOG_WARN(...)  do { printf("[WARN] ");  printf(__VA_ARGS__); } while (0)
#define LOG_INFO(...)  do { printf("[INFO] ");  printf(__VA_ARGS__); } while (0)

#else

#define LOG(...)       do { } while (0)
#define LOG_ERROR(...) do { } while (0)
#define LOG_WARN(...)  do { } while (0)
#define LOG_INFO(...)  do { } while (0)

#endif //__UTILITY_PRINTF_H__
#endif //__UTILITY_LOG_H__