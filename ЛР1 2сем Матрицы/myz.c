#include <math.h>
#include "myz.h"
#include "myf.h"

int sum(Matrix matrix, const int i, const int j){
    int elem = abs((((matrix.matr)[i]).stl)[j]);
    int sum = 0;
    while (elem != 0){
        sum += elem % 10;
        elem = elem / 10;
    }
    return sum;
}

void process(Matrix matrix){
    int n = matrix.lines;
    Line b;
    b.n = n;
    b.stl = malloc(sizeof(int) * n);
    int first = 0;
    int s = 0;
    int s_el = 0;
    int k = 0;
    for (int i = 0; i < n; i++){
        first = sum(matrix, i, 0);
        k = ((matrix.matr)[i]).n;
        for (int j = 0; j < k; j++){
            s_el = sum(matrix, i, j);
            if (s_el == first){
                s += (((matrix.matr)[i]).stl)[j];
            }
        }
        (b.stl)[i] = s;
        s_el = 0;
        s = 0;
    }
    printf("Вектор b: ");
    printLine(b);
    freeLine(&b);
    return;
}