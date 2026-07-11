#include "cases.h"
#include "lab3.h"
#include <readline/readline.h>

int case1(int msize, int *i, KeySpace **ks) {
    char* info;
    int suc = 0;
    char sym;
    char *key;

    printf("Введите информацию для элемента: ");
    info = readline("");
    if (info == NULL) {
        printf("End of File\n");
        free_KeySpace_array(*ks, msize);
        free(info);
        *ks = NULL;
        return -1;
    }

    printf("Введите ключ для элемента: ");
    key = readline("");
    if (key == NULL) {
        printf("End of File\n");
        free_KeySpace_array(*ks, msize);
        free(info);
        *ks = NULL;
        return -1;
    }

    suc = add_el(msize, i, info, ks, key);
    if (suc == -2){
        free_KeySpace_array(*ks, msize);
        fprintf(stderr, "ошибка выделения памяти\n");
        free(key);
        free(info); 
        *ks = NULL;
        return -1;
    }
    if (suc == 1){
        printf("Таблица заполнена\n");
    }
    free(key);
    free(info);
    printf("\n");
    return 0;
}

int case2(int i, KeySpace *ks, int msize) {
    if (i <= 0){
        printf("Таблица пуста\n");
        return 0;
    }
    printf("Введите ключ для поиска: ");
    char *search_key = readline("");
    if (search_key == NULL) {
        printf("End of File\n");
        free_KeySpace_array(ks, msize);
        return -1;
    }
    printf("\n");

    KeySpace* new_ks = find_all(search_key, ks, i, -1, msize);
    free(search_key);
    if (new_ks == NULL){
        printf("Элемент не найден или ошибка при выделении памяти!\n");
        return 0;
    }
    print_key_elements(new_ks);
    return 0;
}

int case3(int i, KeySpace *ks, int msize) {
    if (i <= 0) {
        printf("Таблица пуста\n");
        return 0;
    }
    printf("Введите ключ для поиска: ");
    char *search_key2 = readline("");
    if (search_key2 == NULL) {
        printf("End of File\n");
        free_KeySpace_array(ks, msize);
        return -1;
    }

    int release = 0, suc;
    char sym;
    printf("Введите версию элемента: ");
    suc = scanf("%d%c", &release, &sym);
    if (suc == EOF) {
        printf("End of File\n");
        free(search_key2);
        free_KeySpace_array(ks, msize);
        return -1;
    }
    if (suc != 2 || sym != '\n' || release < 0) {
        printf("Ошибка! Ввод некорректен\n");
        scanf("%*[^\n]%*c");
        free(search_key2);
        return 0;
    }
    printf("\n");

    KeySpace* new_ks2 = find_all(search_key2, ks, i, release, msize);
    free(search_key2);
    if (new_ks2 == NULL) {
        printf("Элемент не найден или ошибка выделения памяти\n");
        return 0;
    }
    print_key_elements(new_ks2);
    free_KeySpace_array(new_ks2, 1);
    return 0;
}

int case4(int *i, KeySpace *ks, int msize) {
    if (*i <= 0) {
        printf("Таблица пуста\n");
        return 0;
    }
    printf("Введите ключ для поиска: ");
    char *search_key3 = readline("");
    if (search_key3 == NULL) {
        printf("End of File\n");
        free_KeySpace_array(ks, msize);
        return -1;
    }

    int release2 = 0, suc;
    char sym;
    printf("Введите версию элемента: ");
    suc = scanf("%d%c", &release2, &sym);
    if (suc == EOF) {
        printf("End of File\n");
        free(search_key3);
        free_KeySpace_array(ks, msize);
        return -1;
    }
    if (suc != 2 || sym != '\n' || release2 < 0) {
        printf("Ошибка! Ввод некорректен\n");
        scanf("%*[^\n]%*c");
        free(search_key3);
        return 0;
    }
    printf("\n");

    suc = del(search_key3, ks, release2, i, msize);
    free(search_key3);
    if (suc == -1) {
        printf("Элемент не найден\n");
    }
    return 0;
}

int case5(int *i, KeySpace *ks, int msize) {
    if (*i <= 0) {
        printf("Таблица пуста\n");
        return 0;
    }
    printf("Введите ключ для поиска: ");
    char *search_key4 = readline("");
    if (search_key4 == NULL) {
        printf("End of File\n");
        free_KeySpace_array(ks, msize);
        return -1;
    }
    printf("\n");

    int suc = del(search_key4, ks, -1, i, msize);
    free(search_key4);
    if (suc == -1) {
        printf("Элемент не найден\n");
    }
    return 0;
}

int case7(int i, KeySpace *ks, int msize) {
    if (i <= 0){
        printf("Таблица пуста\n");
        return 0;
    }
    int has_elements = 0;
    for (int k = 0; k < msize; k++) {
        if (ks[k].busy) {
            print_key_elements(&ks[k]);
            has_elements = 1;
        }
    }
    if (!has_elements) {
        printf("Таблица пуста\n");
    }
    return 0;
}

int case8(Table *table, int *i, int *msize) {
    char *path = readline("Введите путь для импорта таблицы\n");
    if (path == NULL) {
        printf("End of File\n");
        return -1;
    }
    if (strlen(path) == 0) {
        printf("Ошибка! Путь не введен.\n");
        free(path);
        return 0;
    }
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        printf("Файл не обнаружен\n");
        free(path);
        return 0;
    }

    free_KeySpace_array(table->ks, *msize);

    if (fread(msize, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        free(path);
        printf("Ошибка чтения размера таблицы\n");
        return 0;
    }

    table->ks = calloc(*msize, sizeof(KeySpace));
    if (!table->ks) {
        fclose(fp);
        free(path);
        fprintf(stderr, "Ошибка выделения памяти\n");
        return -1;
    }

    *i = 0;
    int result = table_import(table, msize, fp, i);
    fclose(fp);
    free(path);
    return result;
}

int case9(const Table *table, int msize, int *i) {
    if (*i <= 0){
        printf("Таблица пуста\n");
        return 0;
    }
    char *path2 = readline("Введите путь для экспорта таблицы: ");
    if (path2 == NULL) {
        printf("End of File\n");
        return -1;
    }
    if (strlen(path2) == 0) {
        printf("Ошибка! Путь не введен.\n");
        free(path2);
        return 0;
    }
    FILE *fp2 = fopen(path2, "wb");
    if (!fp2) {
        printf("Файл не обнаружен\n");
        free(path2);
        return 0;
    }

    int result = table_export(table, msize, fp2);
    fclose(fp2);
    free(path2);
    return result;
}
