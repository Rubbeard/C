#include "structs.h"
#include "lab3.h"
#include <readline/readline.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(){
    int suc = 0, msize = 0, i = 0, opt = 0;
    char sym;
    while (1){
        printf("Введите размер таблицы: ");
        suc = scanf("%d%c", &msize, &sym);
        if (suc == EOF){
            printf("End of File\n");
            return -1;
        }
        if (suc != 2 || sym != '\n' || msize <= 0){
            printf("Ошибка! Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        printf("\n");
        break;
    }
    KeySpace *ks = calloc(msize, sizeof(KeySpace));
    if (ks == NULL) {
        fprintf(stderr, "Ошибка выделения памяти для таблицы\n");
        return -1;
    }
    while (1){
        printf("1 - Добавить элемент\n2 - Найти все элементы по ключу\n3 - Найти определённый элемент по ключу\n4 - Удалить определённый элемент по ключу\n5 - Удалить все элементы по ключу\n6 - Выход\n7 - Вывод\nВвод: ");
        suc = scanf("%d%c", &opt, &sym);
        if (suc == EOF){
            printf("End of File\n");
            free_KeySpace_array(ks, msize);
            return -1;
        }
        if (suc != 2 || sym != '\n'){
            printf("Ошибка! Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        switch(opt){
            case 1:
                suc = case1(msize, &i, &ks);
                if (suc == -1) return -1;
                continue;
            case 2:
                suc = case2(i, ks, msize);
                if (suc == -1) return -1;
                continue;
            case 3:
                suc = case3(i, ks, msize);
                if (suc == -1) return -1;
                continue;
            case 4:
                suc = case4(i, ks, msize);
                if (suc == -1) return -1;
                continue;
            case 5:
                suc = case5(i, ks, msize);
                if (suc == -1) return -1;
                continue;
            case 6:
                free_KeySpace_array(ks, msize);
                printf("End of File\n");
                return 0;
            case 7:
                if (i <= 0){
                    printf("Таблица пуста\n");
                    continue;
                }
                for (int k = 0; k < i; k++){
                    print_key_elements(&(ks[k]));
                }
                continue;

            default:
                printf("Нет такой опции!\n");
                continue;
        }
    }
}