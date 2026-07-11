#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include "treelib.h"
#include "logic.h"

int main() {
    Tree* tree = (Tree*)malloc(sizeof(Tree));
    if (!tree) {
        fprintf(stderr, "Ошибка выделения памяти");
        return 1;
    }
    tree->head = NULL;

    char sym;
    int suc = 0, opt = 0;

    while (1) {
        printf("Выберите действие:\n");
        printf("1. Добавление нового элемента\n");
        printf("2. Удаление элемента\n");
        printf("3. Поиск элемента по ключу\n");
        printf("4. Вывод элементов вне диапазона\n");
        printf("5. Поиск элемента c наибольшим значением ключа\n");
        printf("6. Выход\n");
        printf("7. Вывод дерева\n");
        printf("8. Дерево на картинке\n");
        printf("9. Сохранить дерево в текстовый файл\n");
        printf("10. Загрузить дерево из текстового файла\n");
        printf("Ввод: ");

        suc = scanf("%d%c", &opt, &sym);
        if (suc == EOF) {
            fprintf(stderr, "End of File\n");
            clearTree(tree);
            free(tree);
            return -1;
        }
        if (suc != 2 || sym != '\n') {
            fprintf(stderr, "Ошибка! Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }

        switch (opt) {
            case 1:
                if (case1(tree) == -1) return -1;
                break;
            case 2:
                if (case2(tree) == -1) return -1;
                break;
            case 3:
                if (case3(tree) == -1) return -1;
                break;
            case 4:
                if (case4(tree) == -1) return -1;
                break;
            case 5:
                if (case5(tree) == -1) return -1;
                break;
            case 6:
                return case6(tree);
            case 7:
                if (case7(tree) == -1) return -1;
                break;
            case 8:
                if (case8(tree) == -1) return -1;
                break;
            case 9:
                if (case9(tree) == -1) return -1;
                break;
            case 10:
                if (case10(tree) == -1) return -1;
                break;
        }
    }
}