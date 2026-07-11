#include "list.h"
#include "myf.h"

int main(){
    while (1){
        printf(">");
        Node *top = myreadline();
        if (top != NULL){
            top = new_str(top);
            printf("New_str:");
            printList(top);
            freeList(&top);
        }
        else {
            return 0;
        }
    }
    return 0;
}