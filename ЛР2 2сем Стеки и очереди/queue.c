#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "list.h"
#include "queue.h"


Node* createNode(const char *id, int ta, int ts) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode){
        printf("ошибка выделения памяти\n");
        return NULL;
    }
    newNode->id = strdup(id);
    newNode->ta = ta;
    newNode->ts = ts;
    newNode->next = newNode->prev = NULL;
    return newNode;
}

int initializeDeque(Deque* dq) {
    dq->front = dq->rear = NULL;
    return 1;
}

int isEmpty(Deque* dq) {
    return (dq == NULL) || (dq->front == NULL);
}

int add_onlyask(Deque* dq, const char *id, int ta, int ts, int **res) {
    Node* newNode = createNode(id, ta, ts);
    if (!newNode) {
        printf("Ошибка выделения памяти\n");
        return -1;
    }
    if (isEmpty(dq)) {
        dq->front = dq->rear = newNode;
        newNode->next = newNode->prev = newNode;
    } 
    
    else {
        Node *current = dq->front;
        int i = 0;
        while ((((*res)[i] < ta && (*res)[i] != 0) || (current->next->id)[0] == '*') && (current != dq->front || i == 0)){
            current = current->next;
            i++;
        }
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev = newNode;
        (newNode->prev)->next = newNode;
        if (i == 0){
            dq->front = newNode;
        }
        if (current == dq->front){
            dq->rear = newNode;
        }
    }
    return 0;
}

int addRear(Deque* dq, const char *id, int ta, int ts) {
    Node* newNode = createNode(id, ta, ts);
    if (isEmpty(dq)) {
        dq->front = dq->rear = newNode;
        newNode->next = newNode->prev = newNode;
    } else {
        newNode->next = dq->front;
        newNode->prev = dq->rear;
        dq->rear->next = newNode;
        dq->front->prev = newNode;
        dq->rear = newNode;
    }
    return 0;
}

void freeDeque(Deque* dq) {
    if (isEmpty(dq)) return;
    
    Node *current = dq->front, *temp;
    do {
        temp = current;
        current = current->next;
        free(temp->id);
        temp->id = NULL;
        free(temp);
        temp = NULL;
    } while (current != dq->front);
    
    dq->front = dq->rear = NULL;
}


void printDeque(Deque* dq, int num, int c) {
    if (isEmpty(dq)) {
        printf("Очередь пуста\n");
        return;
    }
    int m = 0;
    Node* current = dq->front;
    printf("\n%d\n", num);
    do {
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
        current = current->next;
        m += 1;
    } while (current != dq->front);
    printf("\n\n");
}

void add_to_res(Deque *dq, int **res, int ta, int ts, const char *id, int flag){
    int z = 0;
    Node *current = dq->front;
    while (strcmp(current->id, id) != 0){
        current = current->next;
        z++;
    }
    if (z == 0){
        (*res)[z] = ta;
    }
    else if (ta == current->prev->ta){
        (*res)[z] = (*res)[z - 1] + current->prev->ts + 1;
    }
    else{
        if (ta <= (*res)[z - 1] + current->prev->ts){
            (*res)[z] = (*res)[z - 1] + current->prev->ts + 1;
        }
        else {
            (*res)[z] = ta;
        }
    }
    if (z != 0){
        if (flag){
            while (current->next != dq->front){
                current = current->next;
                z++;
                if (current->ta == current->prev->ta){
                    (*res)[z] = (*res)[z - 1] + current->prev->ts + 1;
                }
                else if (current->ta <= (*res)[z - 1] + current->prev->ts){
                    (*res)[z] = (*res)[z - 1] + current->prev->ts + 1;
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
    int flag = 0;
    if (idd[0] == '*'){
        idd++;
        flag = 1;
    }
    for (int i = 0; i < list_size; i++){
        if (id_list[i][0] == '*'){
            if (strcmp(idd, (id_list[i]) + 1) == 0){
                if (flag){
                    idd--;
                }
                free(idd);
                return -1;
            }
        }
        if (strcmp(idd, id_list[i]) == 0){
            if (flag){
                idd--;
            }
            free(idd);
            return -1;
        }
    }
    if (flag){
        idd--;
    }
    free(idd);
    return 0;
}

int ovf(Deque *dq, int b){
    return 0;
}

int res_checker(int **res, const int new_size) {
    if (*res == NULL) {
        *res = (int *)calloc(new_size + 1, sizeof(int));
        if (!res){
            printf("ошибка выделения памяти\n");
            return -1;
        }
    } 
    int old_size = 0;
    *res = (int *)realloc(*res, sizeof(int) * (new_size + 1));
    if (!res){
        printf("ошибка выделения памяти\n");
        return -1;
    }
    for (int j = old_size; j < new_size; j++) {
        (*res)[j] = 0;
    }
    return 0;
}