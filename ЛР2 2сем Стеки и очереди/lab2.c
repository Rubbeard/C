#include <readline/readline.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "lab2.h"

int checker(const char *str, int *min, Deque *dq, int *i, int **res, int **ta_list, int *pos){
    char *s = strdup(str);
    if (!s){
        printf("Ошибка выделения памяти\n");
        return -1;
    }
    int num = 0, suc = 0, list_size = 0, capacity = 0;
    char *token = strtok(s, " \t"), *id = NULL, **tokens_list = NULL;
    suc = mas_check(token, &list_size, &tokens_list, capacity, dq);
    *i = list_size;
    res_checker(res, list_size);
    char **id_list = calloc(list_size, sizeof(char *));
    if (!id_list){
        printf("Ошибка выделения памяти\n");
        free(s);
        return -1;
    }
    for (int j = 0; j < list_size; j++) {
        char *word = tokens_list[j];
        char *copy = strdup(word), *copy2 = strdup(word);
        if (!copy || !copy2) {
            printf("Ошибка выделения памяти\n");
            free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
            return -1;
        }
        char *subtoken = strtok(copy, "/");
        if (subtoken == NULL){
            printf("Ввод некорректен\n");
            free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
            return -1;
        }
        if (subtoken[0] == '*'){
            if (strlen(subtoken) == 1){
                printf("У пациента должен быть ID\n");
                free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
                return -1;
            }
            subtoken += 1;
        }
        id = strdup(subtoken);
        if (!id) {
            printf("Ошибка выделения памяти\n");
            free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
            return -1;
        }
        suc = id_in_q(id, id_list, j);
        if (suc == -1){
            printf("id уже есть\n");
            free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
            free(id);
            return -1;
        }
        num += 1;
        int tm = 0;
        while (subtoken != NULL) {
            subtoken = strtok(NULL, DELIM);
            if (subtoken == NULL) break;
            suc = pac_check(subtoken, s, list_size, tokens_list, copy, copy2, id_list, id, &tm, min, &num);
            if (suc == -1) return -1;
            num += 1;
            if (num % 3 == 2){
                (*ta_list) = (int *)realloc(*ta_list, sizeof(int) * ((*pos) + 1));
                if (!ta_list) {
                    printf("Ошибка выделения памяти\n");
                    free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
                    free(id);
                    return -1;
                }
                (*ta_list)[(*pos)++] = tm;
            }
        }
        if (num != 3){
            printf("Ввод некорректен!\n");
            free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
            free(id);
            return -1;
        }
        id_list[j] = id;
        num = 0;
        add_to_q(copy2, dq, res);
        free_copies(copy, copy2);
    }
    clean(&s,list_size, &tokens_list);
    free_id_list(id_list, list_size);
    return 0;
}

int pac_check(char *subtoken, char *s, int list_size, char **tokens_list, char *copy, char *copy2, char **id_list, char *id, int *tm, int *min, int *num){
    if (sscanf(subtoken, "%d", tm) != 1){
        printf("Ввод времени некорректен!\n");
        free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
        free(id);
        return -1;
    }
    if (*tm <= 0){
        printf("Ошибка! Время должно быть > 0\n");
        free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
        free(id);
        return -1;
    }
    if (*num == 1){
        if (*tm >= *min){
            *min = *tm;
        }
        else {
            printf("Ошибка! Время прихода пациента не может быть меньше времени прихода предыдущего\n");
            free_all(&s, list_size, &tokens_list, copy, copy2, id_list);
            free(id);
            return -1;
        }
    }
    return 0;
}

int mas_check(char *token, int *list_size, char ***tokens_list, int capacity, Deque *dq){
    int suc = 0;
    while (token != NULL) {
        if (*list_size >= capacity) {
            capacity = (capacity == 0) ? 1 : capacity * 2;
            *tokens_list = realloc(*tokens_list, capacity * sizeof(char*));
        }
        suc = ovf(dq, *list_size);
        if (suc == -1){
            printf("Считано только %d пациентов\n", *list_size);
            break;
        }
        (*tokens_list)[(*list_size)++] = strdup(token);
        token = strtok(NULL, " \t");
    }
    return 0;
}

void free_all(char **s, int list_size, char ***tokens_list, char *copy, char *copy2, char **id_list){
    clean(s,list_size, tokens_list);
    free_copies(copy, copy2);
    free_id_list(id_list, list_size);
}

void clean(char **s, int list_size, char ***tokens_list){
    free(*s);
    for (int i = 0; i < list_size; i++) {
        free((*tokens_list)[i]);
    }
    free(*tokens_list);
}

void free_copies(char *copy, char *copy2){
    free(copy);
    free(copy2);
}

void free_id_list(char **id_list, int list_size) {
    if (id_list == NULL) return;
    for (int i = 0; i < list_size; i++) {
        if (id_list[i] != NULL) {
            free(id_list[i]);
            id_list[i] = NULL;
        }
    }
    free(id_list);
}

int add_to_q(const char *str, Deque *dq, int **res){
    char *new_s = strdup(str);
    char *id = strtok(new_s, DELIM);
    int ta = 0, ts = 0, flag = 0;
    sscanf(strtok(NULL, DELIM), "%d", &ta);
    sscanf(strtok(NULL, DELIM), "%d", &ts);
    if (str[0] == '*'){
        flag = add_onlyask(dq, id, ta, ts, res);
        if (flag == -1){
            free(new_s);
            return -1;
        }
        flag = 1;
    }
    else{
        flag = addRear(dq, id, ta, ts);
        if (flag == -1){
            return -1;
        }
    }
    add_to_res(dq, res, ta, ts, id, flag);
    free(new_s);
    return 0;
}

void free_ars(int **res){
    if ((*res) != NULL) {
        free((*res));
    }
}

int end(int **res, Deque *dq){
    freeDeque(dq);
    free(dq);
    dq = NULL;
    free_ars(res);
    *res = NULL;
    return -1;
}

void ta_list_clear(int** list_ptr) {
    if (list_ptr != NULL) {
        free(*list_ptr);
        *list_ptr = NULL;
    }
}

int compare_ints(const void* a, const void* b) {
    int arg1 = *(const int*)a;
    int arg2 = *(const int*)b;
    return (arg1 > arg2) - (arg1 < arg2);
}

int* merge_and_dedup(int* arr1, int size1, int* arr2, int size2, int* result_size) {
    int total_size = size1 + size2;
    int* merged = malloc(total_size * sizeof(int));
    if (!merged){
        printf("Ошибка выделения памяти\n");
        *result_size = 0;
        return NULL;
    }
    if (!merged) {
        *result_size = 0;
        return NULL;
    }
    
    memcpy(merged, arr1, size1 * sizeof(int));
    memcpy(merged + size1, arr2, size2 * sizeof(int));
    
    qsort(merged, total_size, sizeof(int), compare_ints);
    

    int unique_count = 0;
    for (int i = 0; i < total_size; i++) {
        if (i == 0 || merged[i] != merged[i - 1]) {
            unique_count++;
        }
    }
    
    int* result = malloc(unique_count * sizeof(int));
    if (!result) {
        free(merged);
        *result_size = 0;
        return NULL;
    }
    
    int index = 0;
    for (int i = 0; i < total_size; i++) {
        if (i == 0 || merged[i] != merged[i - 1]) {
            result[index++] = merged[i];
        }
    }
    
    free(merged);
    *result_size = unique_count;
    return result;
}

int reset_state(int **res, Deque **dq, int **ta_list, int *min, int *output, int *kolvo, int *i, int *pos) {
    end(res, *dq);
    ta_list_clear(ta_list);
    *dq = malloc(sizeof(Deque));
    if (!dq){
        printf("ошибка выделения памяти\n");
        return -1;
    }
    int suc = initializeDeque(*dq);
    if (suc == -1) return -1;
    *res = calloc(suc, sizeof(int));
    if (!res){
        printf("ошибка выделения памяти\n");
        return -1;
    }
    *min = 0;
    *output = 0;
    *kolvo = 0;
    *i = 0;
    *pos = 0;
    return 0;
}

void print_queue_states(Deque *dq, int *new_res, int res_s, int *res, int i) {
    int j = 0, k = 0;
    while(j < res_s && k < i) {
        if (new_res[j] > 0) {
            if (new_res[j] != res[k]) {
                if (k != 0) {
                    printDeque(dq, new_res[j++], k - 1);
                }
                else {
                    printDeque(dq, new_res[j++], k);
                }
            }
            else {
                printDeque(dq, new_res[j++], k);
                k++;
            }
        }
    }
}