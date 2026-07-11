#include "logic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>

int add_person(Graph* graph) {
    char* name = readline("Введите имя человека: ");
    if (!name) {
        fprintf(stderr, "EOF\n");
        return -1;
    }

    if (add_node(graph, name) == 0) {
        printf("Человек успешно добавлен.\n");
    } else {
        printf("Ошибка! Не удалось добавить человека.\n");
    }

    free(name);
    return 0;
}

int add_relationship(Graph* graph) {
    char* from = readline("Введите имя источника: ");
    if (!from) {
        fprintf(stderr, "EOF\n");
        return -1;
    }

    char* to = readline("Введите имя целевого человека: ");
    if (!to) {
        fprintf(stderr, "EOF\n");
        free(from);
        return -1;
    }

    int weight, suc;
    char sym;
    printf("Введите число от -10 до 10: ");
    suc = scanf("%d%c", &weight, &sym);
    if (suc == EOF){
        fprintf(stderr, "EOF\n");
        free(from);
        free(to);
        return -1;
    }
    else if(suc != 2 || sym != '\n' || weight < -10 || weight > 10){
        fprintf(stderr, "Неверный ввод\n");
        free(from);
        free(to);
        return 0;
    }
    if (add_edge(graph, from, to, weight) == 0) {
        printf("уровень отношения успешно добавлен.\n");
    } else {
        printf("Неверный ввод или человек не найден.\n");
    }

    free(from);
    free(to);
    return 0;
}

int find_connections(Graph* graph) {
    char* name = readline("Введите имя человека: ");
    if (!name) {
        fprintf(stderr, "EOF\n");
        return -1;
    }
    printf("Введите максимальное число рукопожатий: ");
    int max_depth = 0, suc = 0;
    char sym;
    suc = scanf("%d%c", &max_depth, &sym);

    if (suc == EOF){
        fprintf(stderr, "EOF\n");
        free(name);
        return -1;
    }

    if (suc != 2 || sym != '\n' || max_depth < 0){
        fprintf(stderr, "Неверный ввод\n");
        free(name);
        return 0;
    }
    Node* start = find_node(graph, name);

    if (start && max_depth >= 0) {
        int count = 0;
        char** connections = dfs_with_depth(graph, start, max_depth, &count);

        if (connections) {
            printf("Знакомства через %d рукопожатий:\n", max_depth);
            for (int i = 0; i < count; i++) {
                if (connections[i]) {
                    printf("- %s\n", connections[i]);
                    free(connections[i]);
                }
            }
            free(connections);
        } else {
            printf("Ошибка при поиске связей.\n");
        }
    } else {
        printf("Ничего не найдено или недопустимая глубина.\n");
    }

    free(name);
    return 0;
}

int find_shortest_path(Graph* graph) {
    char* from = readline("Введите имя источника: ");
    if (!from) {
        fprintf(stderr, "EOF\n");
        return -1;
    }

    char* to = readline("Введите имя целевого человека: ");
    if (!to) {
        fprintf(stderr, "EOF\n");
        free(from);
        return -1;
    }

    Node* start = find_node(graph, from);
    Node* end = find_node(graph, to);

    if (start && end) {
        int path_length = 0;
        char** path = shortest_positive_path(graph, start, end, &path_length);

        if (path) {
            printf("Кратчайший путь:\n");
            for (int i = path_length - 1; i >= 0; i--) {
                if (path[i]) {
                    printf("%s%s", path[i], (i > 0) ? " -> " : "\n");
                    free(path[i]);
                }
            }
            printf("Длина: %d\n", end->distance);
            free(path);
        } else {
            printf("Нет путей с позитивным отношением.\n");
        }
    } else {
        printf("1 или оба человека не найдены.\n");
    }

    free(from);
    free(to);
    return 0;
}

int find_friend_groups(Graph* graph) {
    int component_count = 0;
    Component* components = find_positive_components(graph, &component_count);

    if (components && component_count > 0) {
        printf("Группы друзей:\n");
        for (int i = 0; i < component_count; i++) {
            printf("Группа %d: ", i + 1);
            for (int j = 0; j < components[i].size; j++) {
                if (components[i].names[j]) {
                    printf("%s%s", components[i].names[j],
                           (j < components[i].size - 1) ? ", " : "\n");
                    free(components[i].names[j]);
                }
            }
            free(components[i].names);
        }
        free(components);
    } else {
        printf("Группы друзей не найдены.\n");
    }

    return 0;
}

int remove_person(Graph* graph) {
    char* name = readline("Введите имя человека для удаления: ");
    if (!name) {
        fprintf(stderr, "EOF\n");
        return -1;
    }
    if (remove_node(graph, name) == 0) {
        printf("Человек удалён.\n");
    } else {
        printf("Ошибка удаления или человек не найден.\n");
    }
    free(name);
    return 0;
}

int remove_relationship(Graph* graph) {
    char* from = readline("Введите имя источника: ");
    if (!from) {
        fprintf(stderr, "EOF\n");
        return -1;
    }
    char* to = readline("Введите имя цели: ");
    if (!to) {
        fprintf(stderr, "EOF\n");
        free(from);
        return -1;
    }
    if (remove_edge(graph, from, to) == 0) {
        printf("Ребро удалено.\n");
    } else {
        printf("Ошибка удаления ребра или ребро не найдено.\n");
    }
    free(from);
    free(to);
    return 0;
}


int print_menu() {
    printf("\nМеню:\n");
    printf("1. Добавить человека\n");
    printf("2. Добавить отношение\n");
    printf("3. Найти связи\n");
    printf("4. Найти минимальный положительный путь\n");
    printf("5. Найти группы друзей\n");
    printf("6. Выход\n");
    printf("7. Удалить отношение\n");
    printf("8. Вывести списки смежности\n");
    printf("9. Удалить человека\n");
    printf("10. Сохранить граф в png\n");
    printf("Выберите опцию: ");
    return 0;
}
