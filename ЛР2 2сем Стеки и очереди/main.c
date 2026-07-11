#include <readline/readline.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "lab2.h"
#include "queue.h"

int main(){
    char sym;
    int opt = 0, suc = 0, min = 0, output = 0, kolvo = 0, pos = 0;
    int *i = malloc(sizeof(int));
    if (!i){
        printf("ошибка выделения памяти\n");
        return -1;
    }
    *i = 0;
    char *input;
    Deque *dq = malloc(sizeof(Deque));
    if (!dq){
        printf("ошибка выделения памяти\n");
        return -1;
    }
    suc = initializeDeque(dq);
    if (suc == -1)return -1;
    int *res = calloc(suc, sizeof(int));
    if (!res){
        printf("ошибка выделения памяти\n");
        end(&res, dq);
        return -1;
    }
    int *ta_list = NULL;
    while (1){ 
        printf("1 - Создать очередь\n2 - Вывести порядок очереди\n3 - Завершить работу\n> ");
        suc = scanf("%d%c", &opt, &sym);
        if (suc == EOF){
            free(i);
            printf("End of File\n");
            ta_list_clear(&ta_list);
            return end(&res, dq);
        }
        if (suc != 2 || sym != '\n'){
            printf("Ошибка! Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        switch(opt){
            case 1:
                if (kolvo != 0){
                    if (reset_state(&res, &dq, &ta_list, &min, &output, &kolvo, i, &pos) == -1) {
                        return -1;
                    }
                }
                input = readline("Введите очередь (id/ta/ts): ");
                if (input == NULL){
                    printf("End of File\n");
                    end(&res, dq);
                    free(i);
                    ta_list_clear(&ta_list);
                    return -1;
                }
                output = checker(input, &min, dq, i, &res, &ta_list, &pos);
                free(input);
                kolvo = 1;
                continue;
            case 2:
                if (isEmpty(dq) || output == -1){
                    printf("Очередь пуста\n");
                    continue;
                }
                int res_s = 0;
                int *new_res = merge_and_dedup(ta_list, pos, res, *i, &res_s);
                print_queue_states(dq, new_res, res_s, res, *i);
                free(new_res);
                continue;
            case 3:
                free(i);
                printf("End of File\n");
                ta_list_clear(&ta_list);
                return end(&res, dq);
            default:
                printf("Такой опции не существует\n");
                continue;
        }
    }
    return 0;
}