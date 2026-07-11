#ifndef LAB3
#define LAB3
#include "structs.h"

int add_el(const int msize, int *i, const char* info, KeySpace **ks, const char *key);

void free_KeySpace_array(KeySpace *ks, int msize);

KeySpace* find_all(const char *key, KeySpace *ks, const int i, const int release, int msize);

void print_key_elements(const KeySpace *ks);

int del(char *key, KeySpace *ks, int release, int *i, int msize);

int table_export(const Table *t, int table_size, FILE *fp);

int table_import(Table *t, int *table_size, FILE *fp, int *k);

unsigned int hash_additive(const char *key);

unsigned int hash_djb2(const char *key);

unsigned int get_hash(const char *key, int table_size, unsigned int attempt);

Table* create_table(int* msize_ptr);

int safe_scanf_int(int *result);
#endif