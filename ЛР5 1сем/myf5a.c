#include "myf5a.h"

void initialize_array(Car *cars, const int len){
    for (int i = 0; i < len; i++){
        cars[i].brand[0] = '\0';
        cars[i].name = '\0';
        cars[i].tkm = 0.0;
    }
}

void free_car_names(Car * cars, const int len){
    for (int i = 0; i < len; i++){
        free(cars[i].name);
        cars[i].name = NULL;
    }
}

int input_handle(Car ** cars, int * len, const char * path, const char * option){
    if (strcmp(option, "std") == 0)
        return stdin_read(cars, len);
    if (strcmp(option, "txt") == 0)
        return txt_read(cars, len, path);
    if (strcmp(option, "bin") == 0)
        return bin_read(cars, len, path);
    
    return 0;
}

void output_handle(Car * cars, const int len, const char * path, const char * option){
    if (strcmp(option, "std") == 0)
        stdout_write(cars, len);
    if (strcmp(option, "txt") == 0)
        txt_write(cars, len, path);
    if (strcmp(option, "bin") == 0)
        bin_write(cars, len, path);
}

int check_tkm(const char *tkm) {
    int bf_dot, af_dot;

    if (sscanf(tkm, "%d.%d", &bf_dot, &af_dot) != 2) {
        fprintf(stderr, "Ошибка:  Поле kilometers in thousands\
        нужно записывать в формате \"0000.0000\".\n");
        return 0;
    }

    if (bf_dot < 0 || af_dot < 0) {
        fprintf(stderr, "Ошибка: некорректное значение пробега\n");
        return 0;
    }

    return 1;
}