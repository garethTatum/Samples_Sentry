#include "utility/pid.h"

void init_pid(pid_constants* pid, double p, double i, double d, double max_value, double base_offset) {
    pid->p = p;
    pid->i = i;
    pid->d = d;
    pid->max_value = max_value;
    pid->base_offset = base_offset;
}

double get_pid_value(pid_constants *pid, double error) {
    double pid_output;
    if (error > 0) {
        // TODO: Deadzone where it sets to zero if error low enough
        printf("PID: %f\n", pid->p * error);
        printf("PID (offset): %f\n", pid->p * error + pid->base_offset);
        pid_output =double_clamp( pid->p * error + pid->base_offset, 0.0, pid->max_value);
    }
    else {
        pid_output =double_clamp( pid->p * error - pid->base_offset, -(pid->max_value), 0.0);
    }
    return pid_output;
}
