#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lab-4b.h"
#include "mystring.h"

#define DELIM " \t"
#define PROMPT "> "

char *process(const char *str){
    char *s = my_strdup(str);
    size_t s_len = my_strlen(s);
    char *res = calloc(s_len + 1, sizeof(char));
    int len = 0;
    char *word = my_strtok(s, DELIM);
    while (word != NULL){
        int vowels_number = vowels_counter(word);
        int odd = vowels_number % 2;
        if (odd == 1){
            size_t w_len = my_strlen(word);
            my_memcpy(res + len, word, w_len * sizeof(char));
            len += w_len;
            res[len] = ' ';
            ++len;
        }
        word = my_strtok(NULL, DELIM);
    }
    free(s);
    if (len > 0) {
        --len;
    }
    res[len] = '\0';
    res = realloc(res, (len + 1) * sizeof(char));
    return res;
}


int vowels_counter(const char *str) {
    int counter = 0;
    const char vowels[11] = "aeiouAEIOU";
    while (*str) {
        char letter = (*str);
        for (int i = 0; vowels[i] != '\0'; i++) {
            if (letter == vowels[i]) {
                counter++;
                break;
            }
        }
        str++;
    }
    return counter;
}

char *get_str(){
    char buf[81] = {0};
    char *res = NULL;
    int len = 0;
    int n = 0;
    do {
        n = scanf("%80[^\n]", buf);
        if (n < 0) {
            if (!res){
                return NULL;
            }
        }
        else if (n > 0) {
            size_t chunk_len = my_strlen(buf);
            int str_len = len + chunk_len;
            res = realloc(res, str_len + 1);
            my_memcpy(res + len, buf, chunk_len);
            len = str_len;
        }
        else {
            scanf("%*c");
        }
    } while (n > 0);
    if (len > 0) {
        res[len] = '\0';
    }
    else {
        res = calloc(1, sizeof(char));
    }

    return res;
}


int main(){
    printf(PROMPT);
    char *input = get_str();
    while (input != NULL) {
        printf("\"%s\"\n", input);
        clock_t start = clock();
        char *output = process(input);
        clock_t end = clock();
        float t = (float)(end - start) / CLOCKS_PER_SEC;
        printf("\"%s\"\n", output);
        printf("time - %f\n", t);
        free(input);
        free(output);
        printf(PROMPT);
        input = get_str();
    }
    return 0;
}