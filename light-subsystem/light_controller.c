#include "light_controller.h"

#include "limits.h"

//Public functions 

bool write_to_file(const char *path, const char *buffer){
    return false;
}

bool read_from_file(const char *path, char *buffer){
    return false;
}

void set_pwm_enable(bool is_enabled){
    fprintf(PATH,"");
}

void set_pwm_period(int period){
}

void set_pwm_duty_cycle(int duty_cycle_duration){

}

// Private functions

int path_join(char* dst, size_t n, const char* src1, const char src2){

    int num_bytes_written = snprintf(dst,n,"%s%s",src1,src2);
    return num_bytes_written; // Includes the null byte
}