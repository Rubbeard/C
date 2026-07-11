#ifndef QUEUE
#define QUEUE
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int isEmpty(Deque* dq);

int add_onlyask(Deque* dq, const char *id, int ta, int ts, int **res);

int addRear(Deque* dq, const char *id, int ta, int ts);

void freeDeque(Deque* dq);

void printDeque(Deque* dq, int num, int j);

void add_to_res(Deque *dq, int **res, int ta, int ts, const char *id, int flag);

int initializeDeque(Deque* dq);

int ovf(Deque *dq, int b);

int res_checker(int **res, const int new_size);

int id_in_q(const char *id, char **id_list, int list_size);

#endif