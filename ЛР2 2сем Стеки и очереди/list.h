#ifndef LIST
#define LIST

typedef struct Node {
    char *id;
    int ta;
    int ts;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct {
    Node* front;
    Node* rear;
} Deque;

Node* createNode(const char *id, int ta, int ts);

#endif