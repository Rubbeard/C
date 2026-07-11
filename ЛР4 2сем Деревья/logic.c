#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include "logic.h"
#include "treelib.h"

int case1(Tree* tree) {
    char* key = readline("Введите ключ: ");
    if (key == NULL) {
        fprintf(stderr, "End of File\n");
        clearTree(tree);
        free(tree);
        return -1;
    }

    char sym;
    unsigned int info;
    int infocheck;
    printf("Введите информационное поле: ");
    int suc;
    suc = scanf("%u%c", &infocheck, &sym);
    if (suc == EOF){
        fprintf(stderr, "End of File\n");
        clearTree(tree);
        free(tree);
        free(key);
        return -1;
    }
    if (suc != 2 || sym != '\n' || infocheck < 0) {
        fprintf(stderr, "Ошибка ввода информации\n");
        scanf("%*[^\n]%*c");
        free(key);
        return 0;
    }
    info = infocheck;
    int result = addNode(tree, key, &info);
    if (result == ERROR_MEMORY) {
        fprintf(stderr, "Ошибка выделения памяти\n");
    } else if (result == ERROR_DUPLICATE) {
        printf("Ошибка: ключ '%s' уже существует\n", key);
    } else {
        printf("Элемент успешно добавлен\n");
    }
    free(key);
    return 0;
}

int case2(Tree* tree) {
    char* key = readline("Введите ключ для удаления: ");
    if (key == NULL) {
        fprintf(stderr, "End of File\n");
        clearTree(tree);
        free(tree);
        return -1;
    }

    int result = removeNodeByKey(tree, key);
    if (result == ERROR_KEY_NOT_FOUND) {
        printf("Ошибка: ключ '%s' не найден\n", key);
    } else {
        printf("Элемент с ключом '%s' удален\n", key);
    }
    free(key);
    return 0;
}

int case3(Tree* tree) {
    char* key = readline("Введите ключ для поиска: ");
    if (key == NULL) {
        fprintf(stderr, "End of File\n");
        clearTree(tree);
        free(tree);
        return -1;
    }

    unsigned int** result;
    int count;
    int res_code = searchByKey(tree, key, &result, &count);

    if (res_code == ERROR_KEY_NOT_FOUND) {
        printf("Ключ '%s' не найден\n", key);
    } else if (res_code == SUCCESS && count == 1) {
        printf("Найдено значение: %u\n", **result);
        free(result);
    } else {
        printf("Ошибка поиска\n");
    }

    free(key);
    return 0;
}

int case4(Tree* tree) {
    char *min = readline("min: ");
    if (min == NULL) {
        fprintf(stderr, "End Of File\n");
        clearTree(tree);
        free(tree);
        return -1;
    }

    char *max = readline("max: ");
    if (max == NULL) {
        fprintf(stderr, "End Of File\n");
        free(min);
        clearTree(tree);
        free(tree);
        return -1;
    }

    printf("Элементы вне [%s, %s] в обратном порядке:\n", min, max);
    printReverseOutsideRange(tree, &min, &max);
    free(min);
    free(max);
    return 0;
}

int case5(Tree* tree) {
    char *res = findMaxKeyNode(tree);
    if (res != NULL){
        printf("Max key: %s\n", res);
        free(res);
    }
    else{
        fprintf(stderr, "Не удалось найти ключ\n");
    }
    return 0;
}

int case6(Tree* tree) {
    clearTree(tree);
    free(tree);
    printf("Выход\n");
    return 1;
}

int case7(Tree* tree) {
    if (!tree || !tree->head) {
        printf("(empty)\n");
        return 0;
    }

    print_tree(tree);
    return 0;
}

int case8(Tree* tree) {
    if (!tree || !tree->head) {
        printf("(empty)\n");
        return 0;
    }

    tree_save_png_simple(tree->head, "tree.dot", "tree.png");
    printf("Дерево сохранено\n");
    return 0;
}

int case9(Tree* tree) {
    if (!tree || !tree->head) {
        printf("(empty)\n");
        return 0;
    }

    const char *filename = "tree.txt";
    tree_save_to_text(tree, filename);
    printf("Дерево сохранено в '%s'\n", filename);
    return 0;
}

int case10(Tree* tree) {
    if (!tree) {
        tree = malloc(sizeof(Tree));
        if (!tree) return -1;
        tree->head = NULL;
    }

    const char *filename = "tree.txt";
    Tree *loaded = tree_load_from_text(tree, filename);
    if (!loaded) {
        fprintf(stderr, "Не удалось загрузить дерево из '%s'\n", filename);
        return -1;
    }

    printf("Дерево успешно загружено из '%s'\n", filename);
    return 0;
}

