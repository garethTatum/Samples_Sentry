#include <stdint.h>
#include <stdio.h>
#include "utility/math.h"

typedef struct pid_constants_t {
    double p;
    double i;
    double d;
    double max_value;
    double base_offset;
} pid_constants;

void init_pid(pid_constants* pid, double p, double i, double d, double max_value, double base_offset);
double get_pid_value(pid_constants* pid, double error);