#include "../H/gui.h"
#include "../H/array.h"
#include "../H/myf.h"
#include "../H/safetyscan.h"
#include <stdio.h>


int init_gui(int **ar, int *memory, int *len) {
    int suc = 0;

    printf("Введите количество элементов: ");
    suc = scan(memory);

    if (suc == -1){
        return eof();
    }

    if (suc == 1){
        return 1;
    }

    suc = init(ar, memory);

    if (suc == 3) {
        printf("Количество элементов должно быть > 0\n");
        return 3;
    }

    *len = *memory;

    int val = 0;
    for (int i = 0; i < *len; i++) {
        printf("value(%d) = ", (i + 1));
        suc = scan(&val);

        if (suc == -1) {
            return eof();
        }

        if (suc == 1){
            return 1;
        }

        fill(*ar, i, val);
    }
    printarr(*ar, *len);
    return 0;
}


int insert_gui(int *ar, int *memory, int *len) {
    int ind = 0;
    int val = 0;
    int suc = 0;

    printf("Введите индекс = ");
    suc = scan(&ind);
    if (suc == -1){
        return eof();
    }

    if (suc == 1){
        printf("Ввод некорректен\n");
        return 1;
    }

    printf("\nВведите значение:");
    suc = scan(&val);

    if (suc == -1){
        return eof();
    }

    if (suc == 1){
        return 1;
    }

    suc = insert(ar, ind, val, len, *memory);

    if (suc == 1) {
        printf("Индекс должен быть > 0\n");
        return 1;
    }

    if (suc == 5) {
        printf("Недостаточно памяти для вставки элемента\n");
        return 5;
    }

    printarr(ar, *len);

    return 0;
}


int del_ind(int *ar, int *memory, int *len) {
    int ind = 0;
    int suc = 0;

    printf("Введите индекс элемента, который хотите удалить: ");
    suc = scan(&ind);

    if (suc == -1){
        return eof();
    }

    if (suc == 1){
        return 1;
    }

    suc = del(ar, ind, len);

    if (suc == 1){
        printf("\nERROR! Array = NULL\n");
        return 1;
    }

    if (suc == 2){
        printf("\nИндекс должен быть в пределах от 0 до %d\n", *len - 1);
        return 2;
    }

    *memory += 1;

    printarr(ar, *len);
    return 0;
}


int eof(){
    printf("\nEnd Of File\n");
    return -1;
}


int printarr(int *ar, const int len) {
    // Вывод массива
    if (ar == NULL) {
        printf("ERROR! array = NULL\n");
        return 1;
    }
    printf("\n Массив: ");
    for (int i = 0; i < len; i++) {
        printf("%d ", ar[i]);
    }
    printf("\n");
    return 0;
}


int add_mem(int **ar, int *memory, int *len) {
    if (*ar == NULL){
        printf("Массив не существует. Инициализируйте его\n");
        return 1;
    }

    int new_mem = 0;
    int suc = 0;

    printf("Добавить количество свободных элементов: ");
    suc = scan(&new_mem);

    if (suc == -1) {
        return eof();
    }

    if (suc == 1) {
        return 1;
    }

    suc = add_memory(ar, memory, new_mem);
    printf("%d", *memory);
    if (suc == 2){
        printf("Добавьте >= 0 элементов");
    }

    printarr(*ar, *len);
    return 0;
}

int del_mem(int **ar, int *memory, int *len) {
    if (*ar == NULL){
        printf("Массив не существует\n");
        return 1;
    }

    int delete = 0;
    int suc = 0;

    printf("Удалить элементы: ");
    suc = scan(&delete);

    if (suc == -1) {
        return eof();
    }

    if (suc == 1) {
        return 1;
    }

    if (delete >= (*memory)) {
        free_mem((*ar));
        (*ar) = NULL;
        *memory = 0;
        *len = 0;
        printf("Массив = NULL. Его нужно инициализировать заново\n");
        return 1;
    }
    if (delete > (*memory) - (*len)){
        *len = (*memory - delete);
    }
    suc = del_memory(ar, memory, delete);
    if (suc == 1){
        printf("Удалите > 0 элементов\n");
        return 1;
    }
    printarr(*ar, *len);
    return 0;
}

int menu(int **ar, int *memory, int *len) {
    printf(
        "1. Инициализация\n"
        "2. Вставка по индексу\n"
        "3. Удаление по индексу\n"
        "4. Моя функция\n"
        "5. Выход\n"
        "6. Вывести массив\n"
        "7. Добавить память\n"
        "8. Удалить память\n"
        "Выбор: "
    );

    int op = 0;
    int suc = 0;

    suc = scan(&op);

    if (suc == -1) {
        return eof();
    }

    if (suc == 1) {
        return 1;
    }
    switch (op) {

        case 1:
            return init_gui(ar, memory, len);

        case 2:
            return insert_gui(*ar, memory, len);

        case 3:
            return del_ind(*ar, memory, len);

        case 4:
            int *ar2 = NULL;
            int len2 = 0;
            int memory2 = 0;
            suc = myfunc(*ar, len, &ar2, &len2, &memory2);

            if (suc == 1) {
                printf("ERROR! Array = NULL\n");
                return 1;
            }

            if (suc == 2) {
                printf("Повторяющихся элементов нет\n");
                return 2;
            }

            if (suc == 3) {
                printf("Индекс должен быть > 0\n");
                return 3;
            }

            if (suc == 0) {
                printf("Последовательность повторяющихся чисел: ");
                for (int i = 0; i < len2; i++){
                    printf("%d ",ar2[i]);
                }
                printarr(*ar, *len);
            }
            
            if (ar2 != NULL) {
                free_mem(ar2);
            }
            break;

        case 5:
            return eof();

        case 6:
            return printarr(*ar, *len);

        case 7:
            return add_mem(ar, memory, len);

        case 8:
            return del_mem(ar, memory, len);

        default:
            printf("Такой опции нет\n");
            break;
    }
    return 0;
}
