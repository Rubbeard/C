#include "treelib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>

int height(const AVLNode *n) {
    return n ? n->height : 0;
}

int max(int a, int b) {
    return a > b ? a : b;
}

AVLNode* create_node(const char *key, const char *value) {
    AVLNode *node = malloc(sizeof(AVLNode));
    if (!node) return NULL;
    node->key = strdup(key);
    node->value = strdup(value);
    if (!node->key || !node->value) {
        free(node->key);
        free(node->value);
        free(node);
        return NULL;
    }
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

AVLNode* rotate_right(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVLNode* rotate_left(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int get_balance(const AVLNode *n) {
    return n ? height(n->left) - height(n->right) : 0;
}

AVLNode* avl_insert(AVLNode *root, const char *key, const char *value, int *err) {
    if (!root) {
        *err = 0;
        AVLNode *node = create_node(key, value);
        if (!node) *err = 2;
        return node;
    }
    int cmp = strcmp(key, root->key);
    if (cmp == 0) {
        *err = 1;
        return root;
    } else if (cmp < 0) {
        root->left = avl_insert(root->left, key, value, err);
    } else {
        root->right = avl_insert(root->right, key, value, err);
    }
    if (*err) return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = get_balance(root);

    if (balance > 1 && get_balance(root->left) >= 0)
        return rotate_right(root);
    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    if (balance < -1 && get_balance(root->right) <= 0)
        return rotate_left(root);
    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }
    return root;
}

AVLNode* min_value_node(AVLNode* node) {
    AVLNode* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

AVLNode* avl_delete(AVLNode *root, const char *key, int *err) {
    if (!root) {
        *err = 1;
        return NULL;
    }
    int cmp = strcmp(key, root->key);
    if (cmp < 0) {
        root->left = avl_delete(root->left, key, err);
    } else if (cmp > 0) {
        root->right = avl_delete(root->right, key, err);
    } else {
        *err = 0;
        if (!root->left || !root->right) {
            AVLNode *temp = root->left ? root->left : root->right;
            free(root->key);
            free(root->value);
            free(root);
            return temp;
        }
        AVLNode *temp = min_value_node(root->right);
        free(root->key);
        free(root->value);
        root->key = strdup(temp->key);
        root->value = strdup(temp->value);
        root->right = avl_delete(root->right, temp->key, err);
    }
    if (!root) return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = get_balance(root);

    if (balance > 1 && get_balance(root->left) >= 0)
        return rotate_right(root);
    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    if (balance < -1 && get_balance(root->right) <= 0)
        return rotate_left(root);
    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }
    return root;
}

AVLNode* avl_find(const AVLNode *root, const char *key) {
    if (!root) return NULL;
    int cmp = strcmp(key, root->key);
    if (cmp == 0) return (AVLNode*)root;
    else if (cmp < 0) return avl_find(root->left, key);
    else return avl_find(root->right, key);
}

AVLNode* avl_find_min_greater(const AVLNode *root, const char *key) {
    AVLNode *res = NULL;
    while (root) {
        if (strcmp(root->key, key) > 0) {
            res = (AVLNode*)root;
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return res;
}

void avl_print_preorder_upto(const AVLNode *root, const char *max_key) {
    if (!root) return;

    if (!max_key || strcmp(root->key, max_key) <= 0) {
        printf("%s : %s\n", root->key, root->value);
        avl_print_preorder_upto(root->left, max_key);
        avl_print_preorder_upto(root->right, max_key);
    } else {
        avl_print_preorder_upto(root->left, max_key);
    }
}

void appu_for_benchmark(const AVLNode *root, const char *max_key) {
    if (!root) return;

    if (!max_key || strcmp(root->key, max_key) <= 0) {
        appu_for_benchmark(root->left, max_key);
        appu_for_benchmark(root->right, max_key);
    } else {
        appu_for_benchmark(root->left, max_key);
    }
}


void avl_free(AVLNode *root) {
    if (!root) return;
    avl_free(root->left);
    avl_free(root->right);
    free(root->key);
    free(root->value);
    free(root);
}

AsciiNode* build_ascii_tree(AVLNode *node) {
    if (!node) return NULL;
    AsciiNode *res = (AsciiNode*)malloc(sizeof(AsciiNode));
    if (!res) return NULL;

    res->label = strdup(node->key ? node->key : "");
    res->lablen = (int)strlen(res->label);
    res->leftChild = build_ascii_tree(node->left);
    res->rightChild = build_ascii_tree(node->right);
    res->left = res->right = 0;
    return res;
}


void free_ascii_tree(AsciiNode *node) {
    if (!node) return;
    free_ascii_tree(node->leftChild);
    free_ascii_tree(node->rightChild);
    free(node->label);
    free(node);
}


void print_level(AsciiNode *node, int x, int level, char *line, int lineSize) {
    if (!node) return;
    if (level == 0) {
        int start = x - node->lablen / 2;
        if (start >= 0 && start + node->lablen < lineSize) {
            memcpy(line + start, node->label, node->lablen);
        }
    } else if (level == 1) {
        if (node->leftChild) {
            line[x - 1] = '/';
        }
        if (node->rightChild) {
            line[x + 1] = '\\';
        }
    } else {
        if (node->leftChild) {
            print_level(node->leftChild, x - 2, level - 2, line, lineSize);
        }
        if (node->rightChild) {
            print_level(node->rightChild, x + 2, level - 2, line, lineSize);
        }
    }
}

int tree_height(AsciiNode *node) {
    if (!node) return 0;
    int lh = tree_height(node->leftChild);
    int rh = tree_height(node->rightChild);
    return (lh > rh ? lh : rh) + 1;
}

void print_avl_tree(AVLNode *root) {
    if (!root) {
        printf("(empty)\n");
        return;
    }

    AsciiNode *proot = build_ascii_tree(root);
    if (!proot) return;

    int h = tree_height(proot);
    int width = 4 * (1 << h);
    char *line = (char*)malloc(width + 1);
    if (!line) {
        free_ascii_tree(proot);
        return;
    }

    for (int level = 0; level < 2*h; level++) {
        memset(line, ' ', width);
        line[width] = '\0';
        print_level(proot, width/2, level, line, width);
        printf("%s\n", line);
    }

    free(line);
    free_ascii_tree(proot);
}


void avl_emit_simple(const AVLNode *node, FILE *f) {
    if (!node) return;

    fprintf(f, "  \"%p\" [label=\"%s | %s\"];\n", (void*)node, node->key, node->value);

    if (node->left) {
        fprintf(f, "  \"%p\" -> \"%p\";\n", (void*)node, (void*)node->left);
        avl_emit_simple(node->left, f);
    }
    if (node->right) {
        fprintf(f, "  \"%p\" -> \"%p\";\n", (void*)node, (void*)node->right);
        avl_emit_simple(node->right, f);
    }
}

void avl_save_dot_simple(const AVLNode *root, const char *dot_path) {
    FILE *f = fopen(dot_path, "w");
    if (!f) return;

    fprintf(f, "digraph AVL {\n");
    fprintf(f, "  node [shape=record];\n");

    if (root) {
        avl_emit_simple(root, f);
    } else {
        fprintf(f, "  empty [label=\"(empty)\"];\n");
    }

    fprintf(f, "}\n");
    fclose(f);
}

void avl_save_png_simple(const AVLNode *root, const char *dot_path, const char *png_path) {
    avl_save_dot_simple(root, dot_path);

    size_t len = strlen(dot_path) + strlen(png_path) + 32;
    char *cmd = malloc(len);
    if (!cmd) return;

    snprintf(cmd, len, "dot -Tpng \"%s\" -o \"%s\"", dot_path, png_path);
    system(cmd);

    free(cmd);
}

void avl_save_to_text_recursive(const AVLNode *root, FILE *f) {
    if (!root) return;
    avl_save_to_text_recursive(root->left, f);
    fprintf(f, "%s\n%s\n", root->key, root->value);
    avl_save_to_text_recursive(root->right, f);
}

void avl_save_to_text(const AVLNode *root, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return;
    avl_save_to_text_recursive(root, f);
    fclose(f);
}


char* read_line_file(FILE *f) {
    if (!f) return NULL;

    int capacity = 16;
    int len = 0;
    char *buffer = malloc(capacity);
    if (!buffer) return NULL;

    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') break;

        if (len + 1 >= capacity) {
            capacity *= 2;
            char *tmp = realloc(buffer, capacity);
            if (!tmp) {
                free(buffer);
                return NULL;
            }
            buffer = tmp;
        }

        buffer[len++] = (char)c;
    }

    if (len == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }

    buffer[len] = '\0';
    return buffer;
}


AVLNode* avl_load_from_text(AVLNode *root, const char *filename) {
    if (!filename) return root;

    avl_free(root);
    root = NULL;

    FILE *f = fopen(filename, "r");
    if (!f) return NULL;

    int err = 0;

    while (1) {
        char *key = read_line_file(f);
        if (!key) break;

        char *value = read_line_file(f);
        if (!value) {
            free(key);
            break;
        }

        root = avl_insert(root, key, value, &err);
        if (err == 2) {
            fprintf(stderr, "Ошибка выделения памяти при загрузке\n");
            free(key);
            free(value);
            avl_free(root);
            fclose(f);
            return NULL;
        }

        free(key);
        free(value);
    }

    fclose(f);
    return root;
}
