#include "myf.h"
#include <stdlib.h>
#include <string.h>

void printMatrix(Matrix matrix) {
    printf("Матрица:\n");
    for (int i = 0; i < matrix.lines; i++) {
        for (int j = 0; j < matrix.matr[i].n; j++) {
            printf("%d ", ((matrix.matr)[i]).stl[j]);
        }
        printf("\n");
    }
}

void freeMatrix(Matrix *matrix) {
    if (matrix->matr != NULL) {
        for (int i = 0; i < matrix->lines; i++) {
            free(matrix->matr[i].stl);
        }
        free(matrix->matr);
        printf("\n");
    }
}

void freeLine(Line *line) {
    if (line) {
        free(line->stl);
        line->stl = NULL;
        line->n = 0;
    }
}

void printLine(Line line){
    for (int l = 0; l < line.n; l++){
        printf("%d ", (line.stl)[l]);
    }
    printf("\n");
}

int input(const char *str, int *st){
    int suc = 0;
    char sym;
    int status = 1;
    int m = 0;
    int len = strlen(str);
    while (status){
        if (len != 1){
            printf("Введите количество %s ", str);
        }
        printf(">");
        suc = scanf("%d%c", &m, &sym);

        printf("\n");

        if (suc == EOF){
            printf("End of File\n");
            *st = -1;
            return -1;
        }

        if (suc != 2 || sym != '\n'){
            printf("Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        if (len != 1){
            if (m <= 0){
                printf("Количество %s должно быть > 0\n", str);
                scanf("%*[^\n]%*c");
                continue;
            }
        }
        status = 0;
    }
    return m;
}