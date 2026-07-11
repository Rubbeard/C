#ifndef MYF
#define MYF
#include <stdio.h>
#include <stdlib.h>

typedef struct Line{
    int n;
    int *stl;
}Line;

typedef struct Matrix{
    int lines;
    Line *matr;
}Matrix;

int input(const char *str, int *st);

void freeMatrix(Matrix *matrix);

void printMatrix(Matrix matrix);

void printLine(Line line);

void freeLine(Line *line);

#endif