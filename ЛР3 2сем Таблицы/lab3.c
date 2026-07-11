#include "lab3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>

int del(char *key, KeySpace *ks, int release, int i) {
    int found = 0;
    for (int j = 0; j < i; j++) {
        if (ks[j].key != NULL && strcmp(ks[j].key, key) == 0) {
            found = 1;
            if (release == -1) {

                Node *current = ks[j].node;
                while (current != NULL) {
                    Node *next = current->next;
                    free(current->info);
                    free(current);
                    current = next;
                }
                free(ks[j].key);
                ks[j].key = NULL;
                ks[j].node = NULL;
            } else {

                Node *prev = NULL;
                Node *current = ks[j].node;
                while (current != NULL && current->release != release) {
                    prev = current;
                    current = current->next;
                }
                if (current == NULL) {
                    return -1;
                }
                if (prev == NULL) {

                    ks[j].node = current->next;
                } else {
                    prev->next = current->next;
                }
                free(current->info);
                free(current);
                if (ks[j].node == NULL) {
                    free(ks[j].key);
                    ks[j].key = NULL;
                }
            }
            break;
        }
    }
    if (!found) {
        return -1;
    }
    return 0;
}

int add_el(const int msize, int *i, unsigned info, KeySpace **ks, const char *key){
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL){
        fprintf(stderr, "ошибка выделения памяти\n");
        return -2;
    }
    new_node->info = malloc(sizeof(unsigned));
    if (new_node->info == NULL) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        free(new_node);
        return -2;
    }
    *(new_node->info) = info;
    new_node->next = NULL;
    for(int j = 0; j < *i; j++){
        if ((*ks)[j].key != NULL && strcmp((*ks)[j].key, key) == 0){
            Node *cur = (*ks)[j].node;
            int z = 1;
            while (cur->next != NULL){
                z += 1;
                cur = cur->next;
            }
            new_node->release = z;
            cur->next = new_node;
            return 0;
        }
    }
    if (*i + 1 > msize){
        for (int l = 0; l < msize; l++){
            if (ks[l]->node == NULL){
                int m = l + 1;
                (*i)--;
                while (m < msize && ks[m]->node == NULL){
                    m += 1;
                }
                if (m == msize){
                    break;
                }
                ks[l]->key = strdup(ks[m]->key);
                if ((*ks)[l].key == NULL) {
                    fprintf(stderr, "Ошибка выделения памяти для ключа\n");
                    return -2;
                }
                free(ks[m]->key);
                ks[l]->node = ks[m]->node;
                ks[m]->node = NULL;
            }
        }
        if (*i + 1 > msize){
            printf("Таблица заполнена!\n");
            free(new_node->info);
            free(new_node);
            return 0;
        }
    }
    (*ks)[*i].key = strdup(key);
    if ((*ks)[*i].key == NULL) {
        fprintf(stderr, "Ошибка выделения памяти для ключа\n");
        free(new_node->info);
        free(new_node);
        return -2;
    }
    new_node->release = 0;
    (*ks)[*i].node = new_node;
    (*i)++;
    return 0;
}

void free_KeySpace_array(KeySpace *ks, int msize) {
    if (ks == NULL) return;

    for (int i = 0; i < msize; i++) {
        if (ks[i].key != NULL){
            free(ks[i].key);
        }

        Node *current = ks[i].node;
        while (current != NULL) {
            Node *next = current->next;
            free(current->info);
            free(current);
            current = next;
        }
    }

    free(ks);
}

KeySpace* find_all(const char *key, KeySpace *ks, const int i, const int release) {
    for (int j = 0; j < i; j++) {
        if (ks[j].key != NULL && strcmp(ks[j].key, key) == 0) {
            if (release == -1){
                return &ks[j];
            }
            Node *cur = ks[j].node;
            while (cur != NULL && cur->release != release){
                cur = cur->next;
            }
            if (cur == NULL){
                return NULL;
            }

            Node *new_node = malloc(sizeof(Node));
            if (new_node == NULL) {
                fprintf(stderr, "Ошибка выделения памяти для нового узла\n");
                return NULL;
            }
            new_node->next = NULL;
            new_node->release = release;
            new_node->info = malloc(sizeof(unsigned));
            if (new_node->info == NULL) {
                fprintf(stderr, "Ошибка выделения памяти для информации узла\n");
                free(new_node);
                return NULL;
            }
            *(new_node->info) = *(cur->info);

            KeySpace *new_ks = calloc(1, sizeof(KeySpace));
            if (new_ks == NULL) {
                fprintf(stderr, "Ошибка выделения памяти для KeySpace\n");
                free(new_node->info);
                free(new_node);
                return NULL;
            }
            new_ks->key = strdup(key);
            if (new_ks->key == NULL) {
                fprintf(stderr, "Ошибка выделения памяти для ключа\n");
                free(new_node->info);
                free(new_node);
                free(new_ks);
                return NULL;
            }
            new_ks->node = new_node;
            return new_ks;
        }
    }
    return NULL;
}

void print_key_elements(const KeySpace *ks) {
    if (ks == NULL || ks->key == NULL || ks->node == NULL) {
        printf("Нет элемента.\n");
        return;
    }
    Node *current = ks->node;
    while (current != NULL) {
        printf("Элемент по ключу %s release №%d\n", ks->key, current->release);
        printf("info: %u\n", *(current->info));
        printf("\n");
        current = current->next;
    }
}

int case1(int msize, int *i, KeySpace **ks) {
    unsigned info = 0;
    int info_copy = 0, suc = 0;
    char sym;
    char *key;

    printf("Введите информацию для элемента: ");
    suc = scanf("%d%c", &info_copy, &sym);
    if (suc == EOF) {
        printf("End of File\n");
        free_KeySpace_array(*ks, msize);
        return -1;
    }
    if (suc != 2 || sym != '\n' || info_copy < 0) {
        printf("Ошибка! Ввод некорректен\n");
        scanf("%*[^\n]%*c");
        return 1;
    }
    info = info_copy;

    printf("Введите ключ для элемента: ");
    key = readline("");
    if (key == NULL) {
        printf("End of File\n");
        free_KeySpace_array(*ks, msize);
        return -1;
    }

    suc = add_el(msize, i, info, ks, key);
    if (suc == -2){
        free_KeySpace_array(*ks, msize);
        return -1;
    }
    free(key);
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
    KeySpace* new_ks = find_all(search_key, ks, i, -1);
    free(search_key);
    if (new_ks == NULL){
        printf("Элемент не найден!\n");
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

    KeySpace* new_ks2 = find_all(search_key2, ks, i, release);
    free(search_key2);
    if (new_ks2 == NULL) {
        printf("Элемент не найден\n");
        return 0;
    }
    print_key_elements(new_ks2);
    free_KeySpace_array(new_ks2, 1);
    return 0;
}

int case4(int i, KeySpace *ks, int msize) {
    if (i <= 0) {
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

    suc = del(search_key3, ks, release2, i);
    free(search_key3);
    if (suc == -1) {
        printf("Элемент не найден\n");
    }
    return 0;
}

int case5(int i, KeySpace *ks, int msize) {
    if (i <= 0) {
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

    int suc = del(search_key4, ks, -1, i);
    free(search_key4);
    if (suc == -1) {
        printf("Элемент не найден\n");
    }
    return 0;
}