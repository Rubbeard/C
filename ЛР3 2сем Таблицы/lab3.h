#ifndef LAB3
#define LAB3
#include "structs.h"

int add_el(const int msize, int *i, unsigned info, KeySpace **ks, const char *key);

void free_KeySpace_array(KeySpace *ks, int msize);

KeySpace* find_all(const char *key, KeySpace *ks, const int i, const int release);

void print_key_elements(const KeySpace *ks);

int del(char *key, KeySpace *ks, int release, int i);

int case1(int msize, int *i, KeySpace **ks);

int case2(int i, KeySpace *ks, int msize);

int case3(int i, KeySpace *ks, int msize);

int case4(int i, KeySpace *ks, int msize);

int case5(int i, KeySpace *ks, int msize);
#endif