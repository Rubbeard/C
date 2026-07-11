#include <stdlib.h>
#include "mystring.h"

char *my_strdup(const char *str) {
    size_t length = my_strlen(str);

    char *new_str = (char*)malloc(length + 1);
    if (new_str == NULL) {
        return NULL;
    }

    for (int i = 0; i <= length; i++) { 
        new_str[i] = str[i];
    }

    return new_str;
}

int my_strlen(const char* str) {
    size_t length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

char *my_strtok(char *str, const char *delim) {
    static char *last = NULL;
    if (str != NULL) {
        last = str;
    }
    if (last == NULL) {
        return NULL; 
    }

    while (*last != '\0' && my_strchr(delim, *last) != NULL) {
        last++;
    }

    if (*last == '\0') {
        return NULL;
    }

    char *start = last;

    while (*last != '\0' && my_strchr(delim, *last) == NULL) {
        last++;
    }

    if (*last != '\0') {
        *last = '\0';
        last++;
    }

    return start;
}

char *my_strchr(const char *str, char ch) {
    while (*str) {
        if (*str == ch) {
            return (char *)str;
        }
        str++;
    }

    if (ch == '\0') {
        return (char *)str;
    }

    return NULL;
}

void *my_memcpy(void *dest, const void *src, int n) {
    char *d = (char *)dest;
    const char *s = (const char *)src;

    for (int i = 0; i < n; i++) {
        *d++ = *s++;
    }

    return dest;
}