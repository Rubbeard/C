#include "../H/myf.h"
#include "../H/array.h"
#include <stdio.h>

int myfunc(int *ar, int *len, int **ar2, int *len2, int *memory2) {
    if (ar == NULL) {
        return 1;
    }

    if (*len < 2) {
        return 2;
    }
    int counter = 0, suc = 0;

    for (int i = (*len) - 2; i >= 0; i--) {
        while ((i >= 0) && (ar[i + 1] == ar[i])){
            suc = add_memory(ar2, memory2, sizeof(int));
            
            if (suc == -1) {
                return 1;
            }

            suc = insert(*ar2, 0, ar[i + 1], len2, *memory2);

            if (suc == 1) {
                return 3;
            }

            suc = del(ar, i + 1, len);

            if (suc == 1) {
                return 1;
            }

            if (suc == 2) {
                return 3;
            }
            
            counter = 1;
            i--;
        }
        if (counter == 1) {
            suc = add_memory(ar2, memory2, sizeof(int));
            
            if (suc == -1) {
                return 1;
            }
            
            suc = insert(*ar2, 0, ar[i + 1], len2, *memory2);

            if (suc == 1) {
                return 3;
            }
        }
        counter = 0;
    }

    if ((*ar2) == NULL) {
        return 2;
    }
    return 0;
}
