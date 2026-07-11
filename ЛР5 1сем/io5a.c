#include "io5a.h"
#include "myf5a.h"
#include "sort.h"

int stdin_read(Car **cars, int *len) {
    int suc = 0;
    char sym = 0;
    int status = 0;
    while (suc == 0){
        printf("Введите количество структур: ");
        status = scanf("%d%c", len, &sym);

        if (status == EOF){
            printf("End of File\n");
            return 1;
        }

        if (sym != '\n' || status == 0 || (*len) <= 0) {
            fprintf(stderr, "ERROR! Некорректный ввод!\n");
            scanf("%*[^\n]%*c");
            continue;
        }
        suc = 1;
    }

    *cars = malloc(sizeof(Car) * (*len));
    initialize_array(*cars, *len);

    printf("Вводите поля структуры через \";\"\nПоле brand может содержать только буквы, дефис и \
пробелы.\nПоле kilometers in thousands\
нужно записывать в формате \"0000.0000\".\nКаждую структуру писать с новой строки\n");
    char *input = NULL;
    int is_valid = 0;
    char *word;
    char *endptr;
    size_t brand_del = strlen(BRAND_DELIM);
    int flag = 0;
    size_t w_len = 0;
    for (int i = 0; i < *len; i++) {
        input = NULL;
        is_valid = 0;

        while (!is_valid) {
            input = readline(PROMPT);
            if (input == NULL) {
                fprintf(stderr, "Ошибка ввода или был достигнут конец файла\n");
                continue;
            }
            word = strtok(input, DELIM);
            if (word == NULL) {
                fprintf(stderr, "Не ввели поле brand. Повторите ввод\n");
                free(input);
                continue;
            }
            w_len = strlen(word);

            for (size_t i = 0; i < w_len; i++){
                for(size_t j = 0; j < brand_del; j++){
                    if (word[i] == BRAND_DELIM[j]){
                        flag = 1;
                        break;
                    }
                }
                if (flag == 1){
                    break;
                }
            }
            if (flag == 1){
                fprintf(stderr, "Ошибка. Поле brand содержит запрещённые символы\n");
                flag = 0;
                free(input);
                continue;
            }

            strncpy((*cars)[i].brand, word, BRAND_SIZE);
            ((*cars)[i].brand)[BRAND_SIZE] = '\0';

            word = strtok(NULL, DELIM);
            if (word == NULL) {
                fprintf(stderr, "Не ввели поле name. Повторите ввод\n");
                free(input);
                continue;
            }
            (*cars)[i].name = strdup(word);

            word = strtok(NULL, DELIM);
            if (word == NULL) {
                fprintf(stderr, "Не ввели поле kilometers [in thousands]. Повторите ввод\n");
                free((*cars)[i].name);
                free(input);
                continue;
            }

            if (check_tkm(word) == 0) {
                fprintf(stderr, "Ошибка: Неправильно введенный пробег. Повторите ввод\n");
                free((*cars)[i].name);
                free(input);
                continue;
            }
            (*cars)[i].tkm = strtof(word, &endptr);
            is_valid = 1;
            free(input);
        }
    }
    return 0;
}


void stdout_write(Car * cars, const int len){
    int status = 0;
    status = sort_menu(cars, len);
    if (status != 1){
        printf("Вывод\n");
        if (cars == NULL || len == 0) {
            printf("Список машин пуст.\n");;
        }

        printf("Список автомобилей:\n");
        for (int i = 0; i < len; i++) {
            printf("%d. Марка: \"%s\", Имя владельца: \"%s\", Пробег: %f тыс. км\n", i + 1, cars[i].brand, cars[i].name, cars[i].tkm);
        }
    }
}


int txt_read(Car ** cars, int * len, const char * path){
    FILE * file = fopen(path, "r");

    if (file == NULL){
        fprintf(stderr, "Ошибка открытия файла\n");
        return 1;
    }

    if (fscanf(file, "%d\n", len) != 1) {
        fprintf(stderr, "Ошибка чтения длины массива. Убедитесь, что первая строка файла корректна.\n");
        fclose(file);
        return 1;
    }

    *cars = malloc(sizeof(Car) * (*len));
    if (*cars == NULL) {
        fprintf(stderr, "Ошибка выделения памяти.\n");
        fclose(file);
        *len = 0;
        return 1;
    }

    initialize_array(*cars, *len);

    char *input;
    char *word;
    char *endptr;
    size_t w_len = 0;
    int flag = 0;
    size_t brand_del = strlen(BRAND_DELIM);
    for (int i = 0; i < (*len); i++){
        input = myreadline(file);

        if (input == NULL){
            fprintf(stderr,"Ошибка ввода или был достигнут конец файла\n");
            free(input);
            break;
        }

        word = strtok(input, DELIM);

        if (word == NULL){
            fprintf(stderr,"Не ввели поле brand\n");
            free(input);
            break;
        }

        for (size_t i = 0; i < w_len; i++){
            for(size_t j = 0; j < brand_del; j++){
                if (word[i] == BRAND_DELIM[j]){
                    flag = 1;
                    break;
                }
            }
            if (flag == 1){
                break;
            }
        }
        if (flag == 1){
            fprintf(stderr, "Ошибка. Поле brand содержит запрещённые символы\n");
            flag = 0;
            free(input);
            break;
        }

        strncpy((*cars)[i].brand, word, BRAND_SIZE);
        ((*cars)[i].brand)[BRAND_SIZE] = '\0';

        word = strtok(NULL, DELIM);
        if (word == NULL){
            fprintf(stderr,"Ошибка в длине имени\n");
            free(input);
            break;
        }

        word = strtok(NULL, DELIM);

        if (word == NULL){
            fprintf(stderr,"Не ввели поле name\n");
            free(input);
            break;
        }
        
        (*cars)[i].name = strdup(word);

        word = strtok(NULL, DELIM);

        if (word == NULL){
            fprintf(stderr, "Не ввели поле kilometers in thousands\n");
            free(input);
            break;
        }

        if (check_tkm(word) == 0) {
            fprintf(stderr, "Ошибка: Неправильно введенный пробег. Повторите ввод\n");
            free(input);
            break;
        }
        (*cars)[i].tkm = strtof(word, &endptr);
        free(input);
    }
    fclose(file);
    return 0;
}


void txt_write(Car * cars, const int len, const char * path){
    int status = 0;
    status = sort_menu(cars, len);
    if (status != 1){
        FILE * file = fopen(path, "w");
        int name_length = 0;
        fprintf(file, "%d\n", len);
        for (int i = 0; i < len; i++){
            name_length = (cars[i].name == NULL) ? 0: strlen(cars[i].name) + 1;
            fprintf(file, "%s;%d;%s;%f\n", cars[i].brand, name_length, cars[i].name, cars[i].tkm);
        }

        fclose(file);
    }
}


int bin_read(Car ** cars, int * len, const char * path){
    FILE * file = fopen(path, "rb");

    if (file == NULL){
        fprintf(stderr, "Ошибка открытия файла\n");
        return 1;
    }

    if (fread(len, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Ошибка чтения длины массива\n");
        fclose(file);
        return 1;
    }

    (*cars) = malloc(sizeof(Car) * (*len));
    initialize_array(*cars, *len);
    int name_length = 0;
    int i = 0;

    while (i < (*len)){

        if (fread((*cars)[i].brand, sizeof(char), 17, file) != 17) {
            fprintf(stderr, "Ошибка чтения поля brand\n");
            break;
        }
        
        if (fread(&name_length, sizeof(int), 1, file) != 1) {
            fprintf(stderr, "ERROR!");
            break;
        }
        (*cars)[i].name = (char *)calloc(name_length, sizeof(char));

        if ((*cars)[i].name == NULL){
            fprintf(stderr, "Ошибка выделения памяти\n");
            break;
        }

        if (fread((*cars)[i].name, sizeof(char), name_length, file) != name_length) {
            fprintf(stderr, "Ошибка чтения поля name\n");
            break;
        }
        (*cars)[i].name[name_length - 1] = '\0';
        if (fread(&(*cars)[i].tkm, sizeof(float), 1, file) != 1) {
            fprintf(stderr, "Ошибка чтения поля kilometers in thousands\n");
            break;
        }
        i++;
    }

    fclose(file);
    return 0;
}


void bin_write(Car * cars, const int len, const char * path){
    int status = 0;
    status = sort_menu(cars, len);
    if (status != 1){
        FILE * file = fopen(path, "wb");
        fwrite(&len, sizeof(int), 1, file);
        int name_length;
        for (int i = 0; i < len; i++){
            name_length = (cars[i].name == NULL) ? 0: strlen(cars[i].name) + 1;
            fwrite(&(cars[i].brand), sizeof(char), 17, file);
            fwrite(&name_length, sizeof(int), 1 ,file);
            fwrite((cars[i].name), sizeof(char), name_length, file);
            fwrite(&(cars[i].tkm), sizeof(float), 1, file);
        }
        fclose(file);
    }
}


char * myreadline(FILE * file){
    char buf[81] = {0};
    char *res = NULL;
    int len = 0;
    int n = 0;

    do {
        n = fscanf(file, "%80[^\n]", buf);

        if (n < 0){
            if (!res){
                return NULL;
            }
        }
        else if (n > 0) {
            int chunk_len = strlen(buf);
            int str_len = len + chunk_len;
            res = realloc(res, str_len + 1);
            strncpy(res + len, buf, chunk_len);
            len = str_len;
        }
        else {
            fscanf(file, "%*c");
        }
    } while (n > 0); 

    if (len > 0){
        res[len] = '\0';
    }
    else {
        res = calloc(1, sizeof(char));
    }

    return res;
}

void help(){
    printf("Опции программы:\n");
    printf("  -h                  Вывести справку\n");
    printf("  -i <тип>   <путь>   Указать тип ввода (std, txt, bin)\n");
    printf("  -o <тип>   <путь>   Указать тип вывода (std, txt, bin)\n");
}
