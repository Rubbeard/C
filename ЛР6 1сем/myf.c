#include "list.h"
#include "myf.h"

Node * myreadline(){
    char ch = getchar();
    char last;
    if (ch == EOF){
        printf("End of File\n");
        return NULL;
    }
    Node *top = NULL;
    if (ch != '\n'){
        top = createNode(ch);
        printf("%c", ch);
    }

    while (ch != '\n'){
        ch = getchar();
        if (ch == EOF){
            printf("End of File\n");
            freeList(&top);
            return NULL;
        }
        append(&top, ch);
        printf("%c", ch);
    }
    printf("\n");
    return top;
}

Node * new_str(Node *top){
    Node *start = NULL;
    Node *cur = NULL;
    if (top->sym != ' ' && top->sym != '\t'){
        start = top;
        cur = top;
    }
    else {
        while (top && (top->sym == ' ' || top->sym == '\t')){
            top = pop(top);
        }
        start = top;
        cur = top;
    }
    if (!top){
        return NULL;
    }
    Node *end = NULL;
    Node *before = NULL;
    while (cur->sym != '\n'){
        while (cur->next && cur->next->sym != ' ' && cur->next->sym != '\t' && cur->sym != '\n' && cur->next->sym != '\n'){
            cur = cur->next;
        }
        end = cur;
        while (start != end){
            if (start->sym == end->sym){
                start = pop(start);
                if (before != NULL){
                    before->next = start;
                }
                else{
                    top = start;
                }
            }
            else {
                before = start;
                start = start->next;
            }
        }
        cur = cur->next;
        before = cur;
        if (cur->sym == '\n'){
            break;
        }
        while (cur->next->sym == ' ' || cur->next->sym == '\t'){
            cur->next = pop(cur->next);
            before->next = cur->next;
        }
        cur = cur->next;
        start = cur;
    }
    return top;
}

void printList(Node* top) {
    Node *temp = top;
    while (temp) {
        printf("%c", temp->sym);
        temp = temp->next;
    }
}

void freeList(Node** top) {
    Node* temp;
    while (*top) {
        temp = *top;
        *top = (*top)->next;
        free(temp);
    }
    *top = NULL;
}