#ifndef  __UTILITY_PID_H__
#define  __UTILITY_PID_H__

#include <stdint.h>
#include <stdio.h>
#include "utility/math.h"

#define PID_DEAD_ZONE 5

typedef struct pid_constants_t {
    double p;
    double i;
    double d;
    char *name;
    double sum_error;
    double prev_error;
    char prev_error_set;
    double max_value;
    double max_integral_value;
    double base_offset;
} pid_constants;

void init_pid(pid_constants* pid, const char *name, double p, double i, double d, double max_value, double max_integral_value, double base_offset);
void reset_pid(pid_constants* pid);
double get_pid_value(pid_constants* pid, double error);

#endif //__UTILITY_PID_H__