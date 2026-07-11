#include <stdlib.h>
#include "../H/gui.h"


int main() {
    int *ar = NULL;
    int memory = 0;
    int state = 0;
    int len = 0;

    while (state != -1) {
        state = menu(&ar, &memory, &len);
    }
    if (ar != NULL) {
        free(ar);
    }
    return 0;
}
