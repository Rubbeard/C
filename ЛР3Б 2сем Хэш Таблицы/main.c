#include "structs.h"
#include "lab3.h"
#include "cases.h"
#include <readline/readline.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(){
    int suc = 0, msize = 0, i = 0, opt = 0;
    char sym;
    Table* table = create_table(&msize);
    if (!table) {
        return -1;
    }
    while (1){
        printf("1 - Добавить элемент\n2 - Найти все элементы по ключу\n3 - Найти определённый элемент по ключу\n4 - Удалить определённый элемент по ключу\n5 - Удалить все элементы по ключу\n6 - Выход\n7 - Вывод\n8 - Импорт таблицы\n9 - Экспорт таблицы\n");
        suc = safe_scanf_int(&opt);
        if (suc == -1) {
            free_KeySpace_array(table->ks, msize);
            free(table);
            return -1;
        }
        if (suc == 1) {
            continue;
        }

        switch(opt){
            case 1:
                suc = case1(msize, &i, &(table->ks));
                if (suc == -1){
                    if (table->ks != NULL) {
                        free_KeySpace_array(table->ks, msize);
                    }
                    free(table);
                    return -1;
                }
                continue;
            case 2:
                suc = case2(i, table->ks, msize);
                if (suc == -1){
                    free(table);
                    return -1;
                }
                continue;
            case 3:
                suc = case3(i, table->ks, msize);
                if (suc == -1){
                    free(table);
                    return -1;
                }
                continue;
            case 4:
                suc = case4(&i, table->ks, msize);
                if (suc == -1){
                    free(table);
                    return -1;
                }
                continue;
            case 5:
                suc = case5(&i, table->ks, msize);
                if (suc == -1){
                    free(table);
                    return -1;
                }
                continue;
            case 6:
                free_KeySpace_array(table->ks, msize);
                free(table);
                printf("End of File\n");
                return 0;
            case 7:
                suc = case7(i, table->ks, msize);
                continue;
            case 8:
                suc = case8(table, &i, &msize);
                if (suc == -1) {
                    free_KeySpace_array(table->ks, msize);
                    free(table);
                    printf("ошибка чтения или ошибка выделения памяти\n");
                    return -1;
                }
                continue;
            case 9:
                suc = case9(table, msize, &i);
                if (suc == -1){
                    printf("ошибка записи или ошибка выделения памяти\n");
                    free_KeySpace_array(table->ks, msize);
                    free(table);
                    return -1;
                }
                continue;
            default:
                printf("Нет такой опции!\n");
                continue;
        }
    }
}