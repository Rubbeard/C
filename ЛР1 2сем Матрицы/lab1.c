#include <stdio.h>
#include <stdlib.h>
#include "lab1.h"

int mat(){
    int *st = malloc(sizeof(int));
    *st = 0;
    int m = input("строк", st);
    if (m == -1){
        free(st);
        return 1;
    }
    Line *matr = malloc(sizeof(Line) * m);
    Matrix mat = {.lines=m, .matr=matr};

    int n = 0;
    int num = 0;
    for (int i = 0; i < m; i++){
        printf("%d строка:\n", i + 1);
        n = input("столбцов", st);
        if (n == -1){
            mat.lines = i;
            freeMatrix(&mat);
            free(st);
            return 1;
        }
        
        ((mat.matr)[i]).n = n;
        ((mat.matr)[i]).stl = malloc(sizeof(int) * n);

        for (int k = 0; k < n; k++){
            printf("Значение строки %d столбца %d: ", i + 1, k + 1);
            num = input("s", st);
            if (*st == -1){
                mat.lines = i + 1;
                freeMatrix(&mat);
                free(st);
                return 1;
            }
            ((mat.matr[i]).stl[k]) = num;
        }
    }
    printMatrix(mat);
    process(mat);
    freeMatrix(&mat);
    free(st);
    return 0;
}