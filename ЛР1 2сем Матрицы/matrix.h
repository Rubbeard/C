#ifndef MAT
#define MAT

#include <stdio.h>

typedef struct Line{
    int n;
    int *stl;
}Line;

typedef struct Matrix{
    int lines;
    Line *matr;
}Matrix;

#endif