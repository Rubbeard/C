#include "sort.h"

#define SHRINK_FACTOR 1.247
int sort_menu(Car *cars, const int len){
    int method = s_mth();

    if (method == 4){
        return 1;
    }

    int field = s_fld();

    if (field == 4){
        return 1;
    }

    int flag = s_flg();

    if (flag == 4){
        return 1;
    }

    int comp = (flag + 3) * field;
    int (*compar)(const void *, const void *);
    switch(comp){
        case 4:
            compar = comparator1;
            break;
        case 5:
            compar = comparator2;
            break;
        case 8:
            compar = comparator3;
            break;
        case 10:
            compar = comparator4;
            break;
        case 12:
            compar = comparator5;
            break;
        case 15:
            compar = comparator6;
            break;
    }

    switch (method){
        case 1:
            qsort(cars, len, sizeof(Car), compar);
            break;
        case 2:
            combSort(cars, len, compar);
            break;
        case 3:
            binary(cars, len, compar);
            break;
        default:
            printf("Ошибка\n");
            return 1;
    }
}

int s_mth(){
    int status = 1;
    int method = 0;
    char sym;
    int suc = 0;
    while (status == 1){
        printf("Выберите метод сортировки:\n1 - Быстрая сортировка\n2 - Сортировка расчёской (Comb sort)\n\
3 - Сортировка вставками с бинарным поиском\n->");
        suc = scanf("%d%c", &method, &sym);

        if (suc == EOF){
            printf("End of File\n");
            return 4;
        }

        if (suc != 2 || sym != '\n'){
            printf("Некорректный ввод!\n");
            scanf("%*[^\n]%*c");
            continue;
        }

        return method;
    }
}


int s_fld(){
    int field = 0;
    int suc = 0;
    char sym;
    int status = 1;
    while (status == 1){
        printf("Выберите поле для сортировки:\n1 - brand\n2 - name\n3 - tkm\n->");
        suc = scanf("%d%c", &field, &sym);

        if (suc == EOF){
            printf("End of File\n");
            return 4;
        }

        if (suc != 2 || sym != '\n' || field < 1 || field > 3){
            printf("Некорректный ввод!\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        return field;
    }
}


int s_flg(){
    int flag = 0;
    int suc = 0;
    char sym;
    int status = 1;
    while (status == 1){
        printf("Выберите направление сортировки:\n1 - по возрастанию\n2 - по убыванию\n->");

        int flag = 0;
        suc = scanf("%d%c", &flag, &sym);
        if (suc == EOF){
            printf("End of File\n");
            return 4;
        }
        if (suc != 2 || sym != '\n' || flag < 1 || flag > 2){
            printf("Некорректный ввод!\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        return flag;
    }
}


void combSort(Car * cars, const int size, int (*comparator)(const void *, const void *)) {
    int gap = size;
    int swapped = 1;

    while (gap > 1 || swapped) {
        gap = (int)(gap / SHRINK_FACTOR);
        if (gap < 1) {
            gap = 1;
        }
            
        swapped = 0;
        for (int i = 0; i + gap < size; i++) {
            if (comparator(&(cars)[i], &(cars)[i + gap])) {
                Car temp = (cars)[i];
                (cars)[i] = (cars)[i + gap];
                (cars)[i + gap] = temp;
                swapped = 1;
            }
        }
    }
}


int binarySearch(Car *cars, int low, int high, int key, int (*comparator)(const void *, const void *)) {
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (comparator(&(cars)[mid], &(cars)[key]) > 0){
            high = mid;
        }
        else{
            low = mid + 1;
        }
    }
    return low;
}

void binary(Car *cars, const int size, int (*comparator)(const void *, const void *)) {
    for (int i = 1; i < size; i++) {
        Car key = cars[i];
        int j = i - 1;

        int loc = binarySearch(cars, 0, j + 1, i, comparator);

        while (j >= loc) {
            cars[j + 1] = cars[j];
            j--;
        }
        cars[loc] = key;
    }
}

int comparator1(const void *brand1, const void *brand2){
    const Car *car1 = (const Car *)brand1;
    const Car *car2 = (const Car *)brand2;
    if (strcmp(car1->brand, car2->brand) > 0){
        return 1;
    }
    return 0;
}

int comparator2(const void *brand1, const void *brand2){
    const Car *car1 = (const Car *)brand1;
    const Car *car2 = (const Car *)brand2;
    if (strcmp(car1->brand, car2->brand) < 0){
        return 1;
    }
    return 0;
}

int comparator3(const void *name1, const void *name2){
    const Car *car1 = (const Car *)name1;
    const Car *car2 = (const Car *)name2;
    if (strcmp(car1->name, car2->name) > 0) {
        return 1;
    }
    return 0;
}

int comparator4(const void *name1, const void *name2){
    const Car *car1 = (const Car *)name1;
    const Car *car2 = (const Car *)name2;
    if (strcmp(car1->name, car2->name) < 0) {
        return 1;
    }
    return 0;
}

int comparator5(const void *tkm1, const void *tkm2){
    const Car *car1 = (const Car *)tkm1;
    const Car *car2 = (const Car *)tkm2;
    
    if (car1->tkm > car2->tkm) {
        return 1;
    }
    return 0;
}

int comparator6(const void *tkm1, const void *tkm2){
    const Car *car1 = (const Car *)tkm1;
    const Car *car2 = (const Car *)tkm2;
    
    if (car1->tkm < car2->tkm) {
        return 1;
    }
    return 0;
}