#include "lab3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>

Table* create_table(int* msize_ptr) {
    int suc, msize;
    char sym;

    while (1) {
        printf("Введите размер таблицы: ");
        suc = scanf("%d%c", &msize, &sym);
        
        if (suc == EOF) {
            printf("End of File\n");
            return NULL;
        }

        if (suc != 2 || sym != '\n' || msize <= 0) {
            printf("Ошибка! Ввод некорректен\n");
            scanf("%*[^\n]%*c");
            continue;
        }

        printf("\n");
        break;
    }

    Table* table = malloc(sizeof(Table));
    if (!table) {
        fprintf(stderr, "Ошибка выделения памяти для таблицы\n");
        return NULL;
    }

    table->ks = calloc(msize, sizeof(KeySpace));
    if (table->ks == NULL) {
        free(table);
        fprintf(stderr, "Ошибка выделения памяти для таблицы\n");
        return NULL;
    }

    *msize_ptr = msize;
    return table;
}

unsigned int hash_additive(const char *key) {
    unsigned int hash = 0;
    while (*key) {
        hash += (unsigned char)*key;
        key++;
    }
    return hash;
}

unsigned int hash_djb2(const char *key) {
    unsigned int hash = 5381;
    int c;
    
    while ((c = *key++)) {
        hash = ((hash << 5) + hash) + c;
    }
    
    return hash;
}

unsigned int get_hash(const char *key, int table_size, unsigned int attempt) {
    unsigned int h1 = hash_additive(key) % table_size;
    unsigned int h2 = hash_djb2(key) % (table_size - 1) + 1;
    return (h1 + attempt * h2) % table_size;
}

int del(char *key, KeySpace *ks, int release, int *i, int msize) {
    int found = 0;
    unsigned int attempt = 0;
    unsigned int index = get_hash(key, msize, attempt);
    while (((ks)[index].key != NULL && strcmp((ks)[index].key, key) != 0)  && (ks)[index].busy != 0 && attempt < msize){
        attempt++;
        index = get_hash(key, msize, attempt);
    }
    if (ks[index].busy > 0) {
        found = 1;
        if (release == -1) {
            Node *current = ks[index].node;
            while (current != NULL) {
                Node *next = current->next;
                free(current->info);
                free(current);
                current = next;
            }
            free(ks[index].key);
            ks[index].key = NULL;
            ks[index].node = NULL;
            ks[index].busy = -1;
            (*i)--;
        } else {
            Node *prev = NULL;
            Node *current = ks[index].node;
            while (current != NULL && current->release != release) {
                prev = current;
                current = current->next;
            }
            if (current == NULL) {
                return -1;
            }
            if (prev == NULL) {
                ks[index].node = current->next;
            } else {
                prev->next = current->next;
            }
            free(current->info);
            free(current);
            if (ks[index].node == NULL) {
                free(ks[index].key);
                ks[index].key = NULL;
                ks[index].busy = -1;
                (*i)--;
            }
        }
    }
    if (!found) {
        return -1;
    }
    return 0;
}

int add_el(const int msize, int *i, const char* info, KeySpace **ks, const char *key){
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL){
        return -2;
    }
    new_node->info = strdup(info);
    if (!new_node->info) {
        free(new_node);
        return -2;
    }
    new_node->next = NULL;

    unsigned int attempt = 0;
    unsigned int index = get_hash(key, msize, attempt);
    while ((*ks)[index].busy != 0 && attempt < msize) {
        if ((*ks)[index].busy == 1 && strcmp((*ks)[index].key, key) == 0) {
            Node *cur = (*ks)[index].node;
            while (cur->next) cur = cur->next;
            new_node->release = cur->release + 1;
            cur->next = new_node;
            return 0;
        }
        attempt++;
        index = get_hash(key, msize, attempt);
    }
    if ((*ks)[index].busy == 1){
        free(new_node->info);
        free(new_node);
        return 1;
    }

    if ((*ks)[index].busy == -1) {
        if((*ks)[index].key != NULL){
            free((*ks)[index].key);
            (*ks)[index].key = NULL;
        }
    }
    (*ks)[index].key = strdup(key);
    if ((*ks)[index].key == NULL) {
        free(new_node->info);
        free(new_node);
        return -2;
    }
    new_node->release = 0;
    (*ks)[index].node = new_node;
    (*ks)[index].busy = 1;
    (*i)++;
    return 0;
    
}

void free_KeySpace_array(KeySpace *ks, int msize) {
    if (ks == NULL) return;

    for (int i = 0; i < msize; i++) {
        if (ks[i].key != NULL){
            free(ks[i].key);
        }

        Node *current = ks[i].node;
        while (current != NULL) {
            Node *next = current->next;
            free(current->info);
            free(current);
            current = next;
        }
    }

    free(ks);
}

KeySpace* find_all(const char *key, KeySpace *ks, const int i, const int release, int msize) {
    unsigned int attempt = 0;
    unsigned int index = get_hash(key, msize, attempt);
    while (((ks)[index].key != NULL && strcmp((ks)[index].key, key) != 0)  && (ks)[index].busy != 0 && attempt < msize){
        attempt++;
        index = get_hash(key, msize, attempt);
    }
    if (ks[index].busy > 0) {
        if (release == -1){
            return &ks[index];
        }
        Node *cur = ks[index].node;
        while (cur != NULL && cur->release != release){
            cur = cur->next;
        }
        if (cur == NULL){
            return NULL;
        }
        Node *new_node = malloc(sizeof(Node));
        if (new_node == NULL) {
            return NULL;
        }
        new_node->next = NULL;
        new_node->release = release;
        new_node->info = strdup(cur->info);
        if (!new_node->info) {
            free(new_node);
            return NULL;
        }
        KeySpace *new_ks = calloc(1, sizeof(KeySpace));
        if (new_ks == NULL) {
            free(new_node->info);
            free(new_node);
            return NULL;
        }
        new_ks->key = strdup(key);
        if (new_ks->key == NULL) {
            free(new_node->info);
            free(new_node);
            free(new_ks);
            return NULL;
        }
        new_ks->node = new_node;
        new_ks->busy = 1;
        return new_ks;
    }
    return NULL;
}

void print_key_elements(const KeySpace *ks) {
    if (ks == NULL || ks->key == NULL || ks->node == NULL) {
        printf("Нет элемента.\n");
        return;
    }
    Node *current = ks->node;
    while (current != NULL) {
        printf("Элемент по ключу %s release №%d\n", ks->key, current->release);
        printf("info: %s\n", current->info);
        printf("\n");
        current = current->next;
    }
}

int table_export(const Table *t, int table_size, FILE *fp) {
    if (!t || !fp || !t->ks) return -1;

    if (fwrite(&table_size, sizeof(int), 1, fp) != 1) return -1;

    for (int i = 0; i < table_size; i++) {
        KeySpace *ks = &t->ks[i];
        
        if (fwrite(&ks->busy, sizeof(int), 1, fp) != 1) return -1;

        if (ks->busy) {
            size_t key_len = strlen(ks->key) + 1;
            if (fwrite(&key_len, sizeof(size_t), 1, fp) != 1) return -1;
            if (fwrite(ks->key, sizeof(char), key_len, fp) != key_len) return -1;

            size_t node_count = 0;
            Node *node = ks->node;
            while (node) {
                node_count++;
                node = node->next;
            }

            if (fwrite(&node_count, sizeof(size_t), 1, fp) != 1) return -1;

            node = ks->node;
            while (node) {
                if (fwrite(&node->release, sizeof(int), 1, fp) != 1) return -1;

                size_t info_len = strlen(node->info) + 1;
                if (fwrite(&info_len, sizeof(size_t), 1, fp) != 1) return -1;
                if (fwrite(node->info, sizeof(char), info_len, fp) != info_len) return -1;

                node = node->next;
            }
        }
    }

    return 0;
}

int table_import(Table *t, int *table_size, FILE *fp, int *k) {
    if (!t || !fp || !t->ks) return -1;

    for (int i = 0; i < *table_size; i++) {
        KeySpace *ks = &t->ks[i];
        ks->busy = 0;
        ks->key = NULL;
        ks->node = NULL;

        if (fread(&ks->busy, sizeof(int), 1, fp) != 1) return -1;

        if (ks->busy == 1) {
            size_t key_len;
            if (fread(&key_len, sizeof(size_t), 1, fp) != 1) {
                ks->busy = 0;
                return -1;
            }
            
            ks->key = malloc(key_len * sizeof(char));
            if (!ks->key) {
                ks->busy = 0;
                return -1;
            }
            
            if (fread(ks->key, sizeof(char), key_len, fp) != key_len) {
                free(ks->key);
                ks->key = NULL;
                ks->busy = 0;
                return -1;
            }

            size_t node_count;
            if (fread(&node_count, sizeof(size_t), 1, fp) != 1) {
                free(ks->key);
                ks->key = NULL;
                ks->busy = 0;
                return -1;
            }

            Node **current = &ks->node;
            for (size_t j = 0; j < node_count; j++) {
                Node *new_node = malloc(sizeof(Node));
                if (!new_node) {
                    Node *n = ks->node;
                    while (n) {
                        Node *temp = n;
                        n = n->next;
                        free(temp->info);
                        free(temp);
                    }
                    free(ks->key);
                    ks->key = NULL;
                    ks->busy = 0;
                    return -1;
                }

                if (fread(&new_node->release, sizeof(int), 1, fp) != 1) {
                    free(new_node);
                    ks->busy = 0;
                    return -1;
                }

                size_t info_len;
                if (fread(&info_len, sizeof(size_t), 1, fp) != 1) {
                    free(new_node);
                    Node *n = ks->node;
                    while (n) {
                        Node *temp = n;
                        n = n->next;
                        free(temp->info);
                        free(temp);
                    }
                    free(ks->key);
                    ks->busy = 0;
                    return -1;
                }

                new_node->info = malloc(info_len * sizeof(char));
                if (!new_node->info) {
                    free(new_node);
                    ks->busy = 0;
                    return -1;
                }

                if (fread(new_node->info, sizeof(char), info_len, fp) != info_len) {
                    free(new_node->info);
                    free(new_node);
                    ks->busy = 0;
                    return -1;
                }

                new_node->next = NULL;
                *current = new_node;
                current = &(*current)->next;
            }
            (*k)++;
        }
    }
    return 0;
}

int safe_scanf_int(int *result) {
    int suc;
    char sym;
    printf("Ввод: ");
    suc = scanf("%d%c", result, &sym);

    if (suc == EOF) {
        printf("End of File\n");
        return -1;
    }

    if (suc != 2 || sym != '\n') {
        printf("Ошибка! Ввод некорректен\n");
        scanf("%*[^\n]%*c");
        return 1;
    }

    return 0;
}