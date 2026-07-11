#ifndef STRUCTS
#define STRUCTS
#include <stdio.h>

typedef struct Node {
    int release;
    unsigned *info;
    struct Node *next;
} Node;

typedef struct KeySpace {
    char *key;
    Node *node;
} KeySpace;

#endif