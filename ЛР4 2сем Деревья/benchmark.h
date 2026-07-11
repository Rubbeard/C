#ifndef BENCH
#define BENCH
#include "treelib.h"

char* generateRandomKey(int len);

void benchmarkAdd(Tree* tree, char** keys, unsigned int* values, int n, double* duration);

void benchmarkSearch(Tree* tree, char** keys, int n, double* duration);

void benchmarkDelete(Tree* tree, char** keys, int n, double* duration);

void benchmarkPrintOutsideRange(Tree* tree, char* min_key, char* max_key, double* duration);

void benchmarkFindMaxKey(Tree* tree, double* duration);

#endif