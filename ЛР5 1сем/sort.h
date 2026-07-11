#ifndef SORT
#define SORT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "car5a.h"

int sort_menu(Car *cars, const int len);

int s_mth();

int s_fld();

int s_flg();

void combSort(Car * cars, const int size, int (*comparator)(const void *, const void *));

int binarySearch(Car *cars, int low, int high, int key, int (*comparator)(const void *, const void *));

void binary(Car *cars, const int size, int (*comparator)(const void *, const void *));

int comparator1(const void *brand1, const void *brand2);

int comparator2(const void *brand1, const void *brand2);

int comparator3(const void *name1, const void *name2);

int comparator4(const void *name1, const void *name2);

int comparator5(const void *tkm1, const void *tkm2);

int comparator6(const void *tkm1, const void *tkm2);

#endif