#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "treelib.h"

#define KEY_LEN 20

char* generateRandomKey(int len) {
    char* key = malloc(len + 1);
    for (int i = 0; i < len; i++)
        key[i] = 'a' + rand() % 26;
    key[len] = '\0';
    return key;
}

void benchmarkInsert(AVLNode** root, char** keys, char** values, int n, double* duration) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        int err = 0;
        *root = avl_insert(*root, keys[i], values[i], &err);
    }
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkFind(AVLNode* root, char** keys, int n, double* duration) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        AVLNode* res = avl_find(root, keys[i]);
        (void)res;
    }
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkDelete(AVLNode** root, char** keys, int n, double* duration) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        int err = 0;
        *root = avl_delete(*root, keys[i], &err);
    }
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkPrintPreorderUpto(AVLNode* root, const char* max_key, double* duration) {
    clock_t start = clock();
    avl_print_preorder_upto(root, max_key);
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkFindMinGreater(AVLNode* root, const char* key, double* duration) {
    clock_t start = clock();
    AVLNode* res = avl_find_min_greater(root, key);
    (void)res;
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

int main() {
    srand((unsigned int)time(NULL));

    int sizes[] = {100, 500, 1000, 2000, 5000, 10000, 100000, 1000000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    FILE* outputFile = fopen("results.txt", "w");
    if (!outputFile) {
        perror("Не удалось открыть файл для записи");
        return 1;
    }

    printf("size,insert_time,find_time,delete_time,print_preorder_upto_time,min_greater_time\n");
    fprintf(outputFile, "size,insert_time,find_time,delete_time,print_preorder_upto_time,min_greater_time\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];

        char** keys = malloc(n * sizeof(char*));
        char** values = malloc(n * sizeof(char*));
        for (int i = 0; i < n; i++) {
            keys[i] = generateRandomKey(KEY_LEN);
            values[i] = generateRandomKey(KEY_LEN);
        }

        AVLNode* root = NULL;

        double insert_time, find_time, delete_time, print_time, min_greater_time;

        benchmarkInsert(&root, keys, values, n, &insert_time);
        benchmarkFind(root, keys, n, &find_time);
        benchmarkPrintPreorderUpto(root, "zzzzzzzzzzzzzzzzzzz", &print_time);
        char* rand_key2 = generateRandomKey(KEY_LEN);
        benchmarkFindMinGreater(root, rand_key2, &min_greater_time);
        free(rand_key2);

        benchmarkDelete(&root, keys, n, &delete_time);

        printf("%d,%.6f,%.6f,%.6f,%.6f,%.6f\n",
               n, insert_time, find_time, delete_time, print_time, min_greater_time);
        fprintf(outputFile, "%d,%.6f,%.6f,%.6f,%.6f,%.6f\n",
                n, insert_time, find_time, delete_time, print_time, min_greater_time);

        avl_free(root);

        for (int i = 0; i < n; i++) {
            free(keys[i]);
            free(values[i]);
        }
        free(keys);
        free(values);
    }

    fclose(outputFile);
    return 0;
}
