#ifndef IO 
#define IO

#include "car5a.h"
#include <stdio.h>
#include <readline/readline.h>
#include <stdlib.h>
#include <string.h>

int stdin_read(struct Car ** packages, int * length);
void stdout_write(struct Car * packages, const int length);

int txt_read(Car ** packages, int * length, const char * path);
void txt_write(struct Car * packages, const int length, const char * path);

int bin_read(Car ** packages, int * length, const char * path);
void bin_write(Car * packages, const int length, const char * path);
char * myreadline(FILE * file);
void help();

#define DELIM   ";"
#define BRAND_DELIM "0123456789!@#$%^&*()_+=[]{}|\\;:'\"<>,./?\n"
#define PROMPT  "(brand;name;kilometers in thousands): "

#endif