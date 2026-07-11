#include "5V.h"

int main(){
    return timer();
}


int timer(){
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
    int status = 1;
    int ar_num = 0;
    int suc = 0;
    char sym;
    while (status == 1){
        printf("Введите количество массивов: ");
        suc = scanf("%d%c", &ar_num, &sym);

        if (suc == EOF){
            printf("End of File\n");
            return -1;
        }
        if (suc != 2 || sym != '\n'){
            printf("Некорректный ввод!\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        status = 0;
    }
    status = 1;

    int el_num[ar_num];
    int num = 0;
    int k = 0;
    while (status == 1){
        printf("Введите количество элементов в каждом массиве:\n");

        while (k < ar_num){
            printf("Количество элементов в массиве %d ->", k + 1);
            suc = scanf("%d%c", &num, &sym);
            
            printf("\n");

            if (suc == EOF){
                printf("End of File\n");
                return 1;
            }

            if (suc != 2 || sym != '\n'){
                printf("Некорректный ввод!\n");
                scanf("%*[^\n]%*c");
                continue;
            }

            el_num[k] = num;

            k++;
        }
        status = 0;
    }
    FILE * file;
    Car *cars;
    float sum = 0;
    switch (method){
        case 1:
            file = fopen("/home/r/QS.txt", "w");
            for (int i = 0; i < ar_num; i++){
                for (int j = 0; j < 10; j++){
                    cars = ar_gen(el_num[i]);
                    if (cars == NULL){
                        return 1;
                    }
                    clock_t start = clock();
                    qsort(cars, el_num[i], sizeof(Car), compar);
                    clock_t end = clock();
                    sum += (float)(end - start) / CLOCKS_PER_SEC;
                    free(cars);
                    cars = NULL;
                }
                sum = (float)((sum / 10) * 1000);
                fprintf(file, "%f; %d\n", sum, el_num[i]);
                fprintf(stdout,"Среднее время выполнения: %f; Количество элементов в массиве:%d\n", sum, el_num[i]);
                sum = 0;
            }
            fclose(file);
            return 0;
        case 2:
            file = fopen("/home/r/CS.txt", "w");
            for (int i = 0; i < ar_num; i++){
                for (int j = 0; j < 10; j++){
                    cars = ar_gen(el_num[i]);
                    if (cars == NULL){
                        return 1;
                    }
                    clock_t start = clock();
                    combSort(cars, el_num[i], compar);
                    clock_t end = clock();
                    sum += (float)(end - start) / CLOCKS_PER_SEC;
                    free(cars);
                    cars = NULL;
                }
                sum = (float)((sum / 10) * 1000);
                fprintf(file, "%f; %d\n", sum, el_num[i]);
                fprintf(stdout,"Среднее время выполнения: %f; Количество элементов в массиве:%d\n", sum, el_num[i]);
                sum = 0;
            }
            fclose(file);
            return 0;
        case 3:
            file = fopen("/home/r/BS.txt", "w");
            for (int i = 0; i < ar_num; i++){
                for (int j = 0; j < 10; j++){
                    cars = ar_gen(el_num[i]);
                    if (cars == NULL){
                        return 1;
                    }
                    clock_t start = clock();
                    binary(cars, el_num[i], compar);
                    clock_t end = clock();
                    sum += (float)(end - start) / CLOCKS_PER_SEC;
                    free(cars);
                    cars = NULL;
                }
                sum = (float)((sum / 10) * 1000);
                fprintf(file, "%f; %d\n", sum, el_num[i]);
                fprintf(stdout,"Среднее время выполнения: %f; Количество элементов в массиве:%d\n", sum, el_num[i]);
                sum = 0;
            }
            fclose(file);
            return 0;
        default:
            printf("Ошибка\n");
            return 1;
    }
}

Car *ar_gen(const int el_num){
    Car *cars = malloc(el_num * sizeof(Car));
    if (!cars) {
        return NULL;
    }
    int lim = 0;
    char *strName;
    char *strBrand;
    for (int i = 0; i < el_num; i++) {
        lim = (rand() % 16) + 1;
        strBrand = calloc(17, sizeof(char));
        if (!strBrand) {
            return NULL;
        }
        strName = calloc(lim + 1, sizeof(char));
        if (!strName) {
            return NULL;
        }
        for (int j = 0; j < lim; j++){
            strBrand[j] = rand() % 26 + 'A';
            strName[j] = rand() % 26 + 'A';
        }
        strncpy(cars[i].brand, strBrand, BRAND_SIZE);
        cars[i].name = strName;
        cars[i].tkm = (float)rand();
        free(strName);
        strName = NULL;
        free(strBrand);
        strBrand = NULL;
    }
    return cars;
}