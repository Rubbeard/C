#ifndef STRUCTS
#define STRUCTS
#include <stdio.h>

typedef struct Node {
    int release;
    char *info;
    struct Node *next;
}Node;

typedef struct KeySpace {
    int busy;
    char* key;
    Node *node;
}KeySpace;

typedef struct Table{
    KeySpace *ks;
}Table;

#endif