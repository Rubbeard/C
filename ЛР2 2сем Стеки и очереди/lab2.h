#ifndef LAB2
#define LAB2
#include "deque.h"
#include "queue.h"
#define PROMPT "> "
#define DELIM "/"

int checker(const char *str, int *min, Deque *dq, int *i, int **res, int **ta_list, int *pos);

int add_to_q(const char *str, Deque *dq, int **res);

void free_ars(int **res);

int end(int **res, Deque *dq);

void clean(char **s, int list_size, char ***tokens_list);

void free_id_list(char **id_list, int list_size);

void free_copies(char *copy, char *copy2);

int mas_check(char *token, int *list_size, char ***tokens_list, int capacity, Deque *dq);

void free_all(char **s, int list_size, char ***tokens_list, char *copy, char *copy2, char **id_list);

int pac_check(char *subtoken, char *s, int list_size, char **tokens_list, char *copy, char *copy2, char **id_list, char *id, int *tm, int *min, int *num);

void ta_list_clear(int** list_ptr);

int compare_ints(const void* a, const void* b);

int* merge_and_dedup(int* arr1, int size1, int* arr2, int size2, int* result_size);

int reset_state(int **res, Deque **dq, int **ta_list, int *min, int *output, int *kolvo, int *i, int *pos);

void print_queue_states(Deque *dq, int *new_res, int res_s, int *res, int i);

#endif