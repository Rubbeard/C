#include "../H/safetyscan.h"
#include <stdio.h>

int scan(int *val) {
    char sym;
    int input = scanf("%d%c", val, &sym);
    
    if (input == EOF) {
        scanf("%*[^\n]%*c");
        return -1;
    }

    if (input != 2 || sym != '\n') {
        printf("Ввод некорректен\n");
        scanf("%*[^\n]%*c");
        return 1;
    }

    return 0;
}
