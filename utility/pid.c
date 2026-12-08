#include "utility/pid.h"
#include "utility/log.h"

void init_pid(pid_constants* pid, const char *name, double p, double i, double d, double max_value, double max_integral_value, double base_offset) {
    pid->p = p;
    pid->i = i;
    pid->d = d;
    pid->name = name;
    pid->sum_error = 0;
    pid->prev_error_set = 0;
    pid->max_value = max_value;
    pid->max_integral_value = max_integral_value;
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
        LOG_DEBUG("PID %s is within deadzone.\n", pid->name);
        pid_output = 0.0;
    } else {
        pid_output = error > 0 
            ? double_clamp( pid_val + pid->base_offset, 0.0, pid->max_value) 
            : double_clamp( pid_val - pid->base_offset, -(pid->max_value), 0.0);
        pid->prev_error = error;
        pid->sum_error  = double_clamp(pid->sum_error + error, -pid->max_integral_value, pid->max_integral_value);
        pid->prev_error_set = 1;

        LOG_DEBUG("PID %s\nError:%f\nSum Error:%f\nPrev Error:%f\npid_val = %f\nBias:%f\nOutput:%f\n", 
            pid->name, error, pid->sum_error, pid->prev_error, pid_val, pid->base_offset, pid_output);
    }
    return pid_output;
}
