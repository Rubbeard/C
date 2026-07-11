#ifndef LIST
#define LIST
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char sym;
    struct Node* next;
} Node;

Node* createNode(char sym);

void append(Node** top, char sym);

Node* pop(Node *top);

#endif