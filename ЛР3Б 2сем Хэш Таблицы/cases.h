#ifndef CASES_H
#define CASES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"

int case1(int msize, int *i, KeySpace **ks);
int case2(int i, KeySpace *ks, int msize);
int case3(int i, KeySpace *ks, int msize);
int case4(int *i, KeySpace *ks, int msize);
int case5(int *i, KeySpace *ks, int msize);
int case7(int i, KeySpace *ks, int msize);
int case8(Table *table, int *i, int *msize);
int case9(const Table *table, int msize, int *i);

#endif