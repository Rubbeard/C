#ifndef MYF
#define MYF

#include "list.h"

Node * myreadline();

Node * new_str(Node *top);

void printList(Node* top);

void freeList(Node** top);

#endif