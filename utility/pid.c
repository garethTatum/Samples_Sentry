#include "utility/pid.h"

void init_pid(pid_constants* pid, double p, double i, double d, double max_value, double base_offset) {
    pid->p = p;
    pid->i = i;
    pid->d = d;
    pid->sum_error = 0;
    pid->prev_error_set = 0;
    pid->max_value = max_value;
    pid->base_offset = base_offset;
}

void reset_pid(pid_constants *pid) {
    pid->sum_error = 0;
    pid->prev_error_set = 0;
}

double get_pid_value(pid_constants *pid, double error) {
    double pid_output;
    double pid_val = pid->p * error + pid->i * pid->sum_error;

    if (pid->prev_error_set == 1) {
        pid_val += pid->d * pid->prev_error;
    }

    // Set output to 0 if inside the dead zone
    if (error < PID_DEAD_ZONE && error > -PID_DEAD_ZONE) {
        pid_output = 0.0;
    }
    else if (error > 0) {
        printf("PID: %f\n", pid->p * error);
        printf("PID (offset): %f\n", pid->p * error + pid->base_offset);
        pid_output =double_clamp( pid_val + pid->base_offset, 0.0, pid->max_value);
        pid->prev_error = error;
        pid->sum_error += error;
        pid->prev_error_set = 1;
    }
    else {
        pid_output = double_clamp( pid_val - pid->base_offset, -(pid->max_value), 0.0);
        pid->prev_error = error;
        pid->sum_error += error;
        pid->prev_error_set = 1;
    }
    return pid_output;
}
