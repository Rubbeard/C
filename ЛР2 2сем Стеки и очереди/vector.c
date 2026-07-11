#include "vec.h"
#include "queue.h"
#include <string.h>
#include <stdlib.h>

int initializeDeque(Deque* dq) {
    int num = 0, suc = 0;
    suc = num_of_pac(&num);
    if (suc == -1){
        free(dq);
        return -1;
    }
    dq->capacity = num;
    dq->data = calloc(num, sizeof(VectorElement));
    if (!dq->data) {
        printf("Ошибка выделения памяти\n");
        return -1;
    }
    dq->size = 0;
    return num;
}

VectorElement* createElement(const char *id, const int ta, const int ts){
    VectorElement* el = (VectorElement *)malloc(sizeof(VectorElement));
    if (!el) return NULL;
    el->id = strdup(id);
    if (!el->id) {
        free(el);
        return NULL;
    }
    el->ta = ta;
    el->ts = ts;
    return el;
}

int isEmpty(Deque* dq) {
    return dq->size == 0;
}


int add_onlyask(Deque* dq, const char *id, int ta, int ts, int **res) {
    if (dq->size >= dq->capacity){
        printf("Переполнение!\n");
        return -1;
    }
    VectorElement *el = createElement(id, ta, ts);
    if (!el) {
        printf("Ошибка выделения памяти\n");
        return -1;
    }

    if (isEmpty(dq)){
        (dq->data)[0] = *el;
        dq->size++;
    }
    else{
        int i = 0;
        while ((i + 1 < dq->capacity) && (i < dq->size) && (((*res)[i] < ta && (*res)[i] != 0) || (dq->data[i].id[0] == '*'))) {
            i++;
        }
        if (dq->size == dq->capacity){
            printf("Переполнение!\n");
            return -1;
        }
        for (int j = dq->size; j > i; j--) {
            dq->data[j] = dq->data[j-1];
        }

        dq->data[i] = *el;
        dq->size++;
    }
    free(el);
    return 0;
}

int addRear(Deque* dq, const char *id, int ta, int ts) {
    if (dq->size >= dq->capacity){
        printf("Переполнение!\n");
        return -1;
    }
    VectorElement *el = createElement(id, ta, ts);
    dq->data[dq->size++] = *el;
    free(el);
    return 0;
}

void freeDeque(Deque* dq) {
    for (int i = 0; i < dq->size; i++) {
        free(dq->data[i].id);
    }
    free(dq->data);
}

void printDeque(Deque* dq, int num, int c) {
    if (isEmpty(dq)) {
        printf("Очередь пуста\n");
        return;
    }
    int m = 0;
    VectorElement *current = &(dq->data[0]);
    printf("\n%d\n", num);
    do {
        current = &(dq->data[m]);
        if (m == c){
            if ((current->id)[0] == '*'){
                current->id += 1;
                printf("%s  ", current->id);
                current->id -= 1;
            }
            else {
                printf("%s  ", current->id);
            }
        }
        else if (m > c){
            if (current->ta <= num){
                if ((current->id)[0] == '*'){
                    current->id += 1;
                    printf("%s ", current->id);
                    current->id -= 1;
                }
                else{
                    printf("%s ", current->id);
                }
            }
        }
        m += 1;
    } while (m != dq->size);
    printf("\n\n");
}

void add_to_res(Deque *dq, int **res, int ta, int ts, const char *id, int flag){
    int z = 0;
    VectorElement *current = &dq->data[0];
    while (z < dq->size && current->id != NULL && strcmp(current->id, id) != 0){
        if (z + 1 < dq->size) {
            current = &(dq->data[z + 1]);
        } 
        else {
            break;
        }
        z++;
    }
    if (z == 0){
        (*res)[z] = ta;
    }
    else if (ta == dq->data[z - 1].ta){
        (*res)[z] = (*res)[z - 1] + dq->data[z - 1].ts + 1;
    }
    else{
        if (ta <= (*res)[z - 1] + dq->data[z - 1].ts){
            (*res)[z] = (*res)[z - 1] + dq->data[z - 1].ts + 1;
        }
        else {
            (*res)[z] = ta;
        }
    }
    if (z != 0){
        if (flag){
            while (z + 1 < dq->size){
                current = &dq->data[z + 1];
                z++;
                if (current->ta == dq->data[z - 1].ta){
                    (*res)[z] = (*res)[z - 1] + dq->data[z - 1].ts + 1;
                }
                else if (current->ta <= (*res)[z - 1] + dq->data[z - 1].ts){
                    (*res)[z] = (*res)[z - 1] + dq->data[z - 1].ts + 1;
                }
                else{
                    (*res)[z] = current->ta;
                }
            }
        }
    }
}

int id_in_q(const char *id, char **id_list, int list_size){
    char *idd = strdup(id);
    if (idd[0] == '*'){
        idd++;
    }
    for (int i = 0; i < list_size; i++){
        if (id_list[i][0] == '*'){
            if (strcmp(idd, (id_list[i]) + 1) == 0){
                free(idd);
                return -1;
            }
        }
        if (strcmp(idd, id_list[i]) == 0){
            free(idd);
            return -1;
        }
    }
    free(idd);
    return 0;
}

int num_of_pac(int *num){
    int suc = 0;
    char sym;
    while(1){
        printf("Введите количество пациентов: ");
        suc = scanf("%d%c", num, &sym);
        if (suc == EOF){
            return -1;
        }
        if (suc != 2 || sym != '\n' || *num <= 0 || *num > 100){
            printf("Ошибка! Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        break;
    }
    return 0;
}

int ovf(Deque *dq, int b){
    if (b >= dq->capacity){
        printf("Переполнение!\n");
        return -1;
    }
}

int res_checker(int **res, const int new_size){
    return 0;
}