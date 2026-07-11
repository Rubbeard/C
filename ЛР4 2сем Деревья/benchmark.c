#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "benchmark.h"

#define KEY_LEN 8

char* generateRandomKey(int len) {
    char* key = malloc(len + 1);
    for (int i = 0; i < len; i++)
        key[i] = 'a' + rand() % 26;
    key[len] = '\0';
    return key;
}

void benchmarkAdd(Tree* tree, char** keys, unsigned int* values, int n, double* duration) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        addNode(tree, keys[i], &values[i]);
    }
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkSearch(Tree* tree, char** keys, int n, double* duration) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        unsigned int** result = NULL;
        int count;
        searchByKey(tree, keys[i], &result, &count);
        if (result) free(result);
    }
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkDelete(Tree* tree, char** keys, int n, double* duration) {
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        removeNodeByKey(tree, keys[i]);
    }
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkPrintOutsideRange(Tree* tree, char* min_key, char* max_key, double* duration) {
    clock_t start = clock();
    printReverseOutsideRange(tree, &min_key, &max_key);
    clock_t end = clock();
    *duration = (double)(end - start) / CLOCKS_PER_SEC;
}

void benchmarkFindMaxKey(Tree* tree, double* duration) {
    clock_t start = clock();
    char* max_key = findMaxKeyNode(tree);
    clock_t end = clock();
    if (max_key) free(max_key);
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

    printf("size,add_time,search_time,delete_time,print_out_range_time,max_key_time\n");
    fprintf(outputFile, "size,add_time,search_time,delete_time,print_out_range_time,max_key_time\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];

        char** keys = malloc(n * sizeof(char*));
        unsigned int* values = malloc(n * sizeof(unsigned int));
        for (int i = 0; i < n; i++) {
            keys[i] = generateRandomKey(KEY_LEN);
            values[i] = rand();
        }

        Tree* tree = malloc(sizeof(Tree));
        tree->head = NULL;

        double add_time, search_time, delete_time, print_time, maxkey_time;

        benchmarkAdd(tree, keys, values, n, &add_time);
        benchmarkSearch(tree, keys, n, &search_time);

        char* min_key = strdup("aaaaaaa");
        char* max_key = strdup("zzzzzzz");
        benchmarkPrintOutsideRange(tree, min_key, max_key, &print_time);
        free(min_key);
        free(max_key);

        benchmarkFindMaxKey(tree, &maxkey_time);
        benchmarkDelete(tree, keys, n, &delete_time);

        printf("%d,%.6f,%.6f,%.6f,%.6f,%.6f\n", n, add_time, search_time, delete_time, print_time, maxkey_time);
        fprintf(outputFile, "%d,%.6f,%.6f,%.6f,%.6f,%.6f\n", n, add_time, search_time, delete_time, print_time, maxkey_time);

        clearTree(tree);
        free(tree);

        for (int i = 0; i < n; i++) {
            free(keys[i]);
        }
        free(keys);
        free(values);
    }

    fclose(outputFile);
    return 0;
}
