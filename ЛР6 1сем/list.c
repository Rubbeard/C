#include "list.h"

Node* createNode(char sym) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Ошибка выделения памяти\n");
        return NULL;
    }
    newNode->sym = sym;
    newNode->next = NULL;
    return newNode;
}

void append(Node** top, char sym) {
    Node* newNode = createNode(sym);
    if (!newNode){
        return;
    }
    if (*top == NULL) {
        *top = newNode;
        return;
    }
    Node* temp = *top;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
}

Node* pop(Node *top){
    if (top == NULL){
        return NULL;
    }

    Node* ptr_next = top->next;
    free(top);
    top = NULL;
    
    return ptr_next;
}