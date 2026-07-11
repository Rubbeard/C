#include <readline/readline.h>
#include "logic.h"
#include "treelib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_exit(AVLNode *root) {
    printf("EOF\n");
    avl_free(root);
}

int run_program() {
    AVLNode *root = NULL;
    char *key, *value;
    int err, suc = 0, choice;
    char sym;

    while (1) {
        printf("\n1. Добавить\n2. Удалить\n3. Найти\n4. Вывод до ключа\n5. Найти min > ключ\n6. Выход\n7. Вывод дерева\n8. Создать картинку\n9. Сохранить дерево в текстовый файл\n10. Загрузить дерево из файла\nВыбор: ");
        suc = scanf("%d%c", &choice, &sym);
        if (suc == EOF) {
            safe_exit(root);
            return -1;
        }
        if (suc != 2 || sym != '\n'){
            fprintf(stderr, "Ошибка ввода\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Ключ: ");
                key = readline("");
                if (key == NULL){
                    safe_exit(root);
                    return -1;
                }
                printf("Значение: ");
                value = readline("");
                if (value == NULL){
                    safe_exit(root);
                    return -1;
                }
                root = avl_insert(root, key, value, &err);
                if (err == 1){
                    printf("Ошибка: ключ уже существует\n");
                    free(key);
                    key = NULL;
                    free(value);
                    value = NULL;
                }
                else if (err == 2) { 
                    printf("Ошибка выделения памяти\n");
                    free(key);
                    key = NULL;
                    free(value);
                    value = NULL;
                    avl_free(root);
                    return -1; 
                }
                else {
                    printf("Добавлено\n");
                    free(key);
                    key = NULL;
                    free(value);
                    value = NULL;
                }
                break;

            case 2:
                printf("Ключ для удаления: ");
                key = readline("");
                if (key == NULL){
                    safe_exit(root);
                    return -1;
                }
                root = avl_delete(root, key, &err);
                if (err){
                    printf("Ключ не найден\n");
                }
                else printf("Удалено\n");
                free(key);
                key = NULL;
                break;

            case 3:
                printf("Ключ для поиска: ");
                key = readline("");
                if (key == NULL){
                    safe_exit(root);
                    return -1;
                }
                {
                    AVLNode *res = avl_find(root, key);
                    if (res) {
                        printf("%s : %s\n", res->key, res->value);
                    }
                    else {
                        printf("Не найдено\n");
                    }
                }
                free(key);
                key = NULL;
                break;

            case 4:
                printf("Макс. ключ (или пусто): ");
                key = readline("");
                if (key == NULL){
                    safe_exit(root);
                    return -1;
                }
                avl_print_preorder_upto(root, key[0] ? key : NULL);
                free(key);
                key = NULL;
                break;

            case 5:
                printf("Ключ: ");
                key = readline("");
                if (key == NULL){
                    safe_exit(root);
                    return -1;
                }
                {
                    AVLNode *res = avl_find_min_greater(root, key);
                    if (res) printf("%s : %s\n", res->key, res->value);
                    else printf("Нет большего ключа\n");
                }
                free(key);
                key = NULL;
                break;

            case 6:
                avl_free(root);
                return 0;

            case 7:
                print_avl_tree(root);
                break;
            case 8:
                avl_save_png_simple(root, "tree.dot", "tree.png");
                break;
            case 9:
                avl_save_to_text(root, "tree.txt");
                break;
            case 10:
                root = avl_load_from_text(root, "tree.txt");
                printf("Дерево загружено из файла\n");
                break;
            default:
                printf("Нет такой команды\n");
        }
    }
}
