#include "light_controller.h"

#include "limits.h"

//Public functions 

bool write_to_file(const char *path, const char *buffer){

    FILE * file_ptr = fopen(path,"aw");

    if(!is_file_exist(file_ptr)) return false;

    fprintf(file_ptr,"%s",buffer);
    fclose(file_ptr);
    return true;
}

bool read_from_file(const char *path, char *buffer){
    fread();
    return false;
}

void set_pwm_enable(bool is_enabled){
    char* pwm_path = get_pwm_path();
    snprintf(pwm_path,PATH_MAX,"/enable");

    if(is_enabled) write_to_file(pwm_path, "0");
    else write_to_file(pwm_path,"1");
}

void set_pwm_period(int period){
    char* pwm_path = get_pwm_path();
    snprintf(pwm_path,PATH_MAX,"/period");

    char* period_as_str;
    snprintf(period_as_str,2+(size_t)log10(period),"%d",period);

    write_to_file(pwm_path, period_as_str);
}

void set_pwm_duty_cycle(int duty_cycle_duration){
    char* pwm_path = get_pwm_path();
    snprintf(pwm_path,PATH_MAX,"/duty_cycle");

    char* duty_cycle_as_str;
    snprintf(duty_cycle_as_str,2+(size_t)log10(duty_cycle_duration),"%d",duty_cycle_duration);

    write_to_file(pwm_path, duty_cycle_as_str);
}

void export_pwm(void){
    char* export_path = get_export_path();
    write_to_file(export_path,"0");
}

// Private functions
char* get_export_path(void){

    char* export_path = (char*) malloc(PATH_MAX);
    path_join(export_path,sizeof(export_path),PATH,"/export");
    return export_path;
}

char* get_pwm_path(void){

    char* pwm_path = (char*) malloc(PATH_MAX);
    char temp[8];
    snprintf(temp,6,"pwm%d",PWM_CHANNEL); // Max len is 6 w/ null byte
    path_join(pwm_path,sizeof(pwm_path),PATH,temp);
    return pwm_path;
}

int path_join(char* dst, size_t n, const char* src1, const char src2){

    int num_bytes_written = snprintf(dst,n,"%s%s",src1,src2);
    return num_bytes_written; // Includes the null byte
}

bool is_file_exist(const char* path){
    FILE * file_ptr = fopen(path,"r");

    if(!file_ptr){
        fprintf(stderr,"Error: File does not exist %s; %s\n",path,strerr(errno)); fflush(stderr);
        fflush(stderr);
        return false;
    }

    struct stat file_status;

    if(stat(path,&file_status) != 0){
        fprintf(stderr,"Error: File does not exist %s; %s\n",path,strerr(errno)); fflush(stderr);
        fflush(stderr);
        return false;
    }
    fclose(file_ptr);
    return true;
}