#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <string.h>
#include <time.h>
#include "lab-4a.h"

#define DELIM " \t"
#define PROMPT "> "

char *process(const char *str){
    char *s = strdup(str);
    size_t s_len = strlen(s);
    char *res = calloc(s_len + 1, sizeof(char));
    int len = 0;
    char *word = strtok(s, DELIM);
    while (word != NULL){
        int vowels_number = vowels_counter(word);
        int odd = vowels_number % 2;
        if (odd == 1){
            size_t w_len = strlen(word);
            memcpy(res + len, word, w_len * sizeof(char));
            len += w_len;
            res[len] = ' ';
            ++len;
        }
        word = strtok(NULL, DELIM);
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


int main(){
    char *input = readline(PROMPT);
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
        input = readline(PROMPT);
    }
    return 0;
}