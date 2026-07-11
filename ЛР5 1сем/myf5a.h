#ifndef FUNC
#define FUNC

#include "car5a.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "io5a.h"

void free_car_names(Car * cars, const int len);
void initialize_array(struct Car * cars, const int len);

int input_handle(Car ** cars, int * len, const char * path, const char * option);
void output_handle(Car * cars, const int len, const char * path, const char * option);
int check_tkm(const char * tkm);
#endif