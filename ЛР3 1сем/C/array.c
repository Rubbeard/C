#include "../H/array.h"
#include <stdlib.h>

int del(int *ar, const int ind, int *len) {
    if (ar == NULL) {
        return 1;
    }
    
    if ((ind < 0) || (ind > (*len) - 1)) {
        return 2;
    }

    int i = ind;

    for (i; i < (*len) - 1; i++) {
        ar[i] = ar[i + 1];
    }

    *len -= 1;
    return ZERO;
}

int insert(int *ar, int ind, const int val, int *len, int memory) {
    if (*len == memory) {
        return 5;
    }
    if (ind < 0) {
        return 1;
    }

    if (ind > (*len) - 1) {
        ind = *len;
    }

    for (int i = *len; i > ind; i--) {
        ar[i] = ar[i - 1];
    }
    ar[ind] = val;
    *len += 1;
    return ZERO;
}

int init(int **ar, int *memory) {
    if (*memory <= 0) {
        return 3;
    }
    int addmem = (*memory) * sizeof(int);
    add_memory(ar, &addmem, ZERO);
    return 0;
}

int fill(int *ar, const int ind, const int val) {
    ar[ind] = val;
    return ZERO;
}


int add_memory(int **ar, int *memory, const int new_mem) {
    if (new_mem < 0){
        return 2;
    }
    (*ar) = (int *) realloc(*ar, ((*memory) + new_mem) * sizeof(int));
    *memory += new_mem;
    if ((*ar) == NULL) {
        return -1;
    }
    return ZERO;
}

int del_memory(int **ar, int *memory, const int delete) {
    if (delete <= 0) {
        return 1;
    }
    (*ar) = (int *) realloc(*ar, ((*memory) - delete) * sizeof(int));
    if (((*ar) == NULL) && ((*memory) != delete)) {
        return -1;
    }
    *memory -= delete;
    return ZERO;
}

int free_mem(int *ar) {
    free(ar);
    return 0;
}
