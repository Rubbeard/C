#ifndef ARRAY_H
#define ARRAY_H
#define ZERO 0

int del(int * , const int , int *);

int insert(int * , int , const int , int * , int);

int init(int ** , int *);

int fill(int * , const int, const int);

int add_memory(int ** , int * , const int);

int del_memory(int ** , int * , const int);

int free_mem(int *);
#endif //ARRAY_H
