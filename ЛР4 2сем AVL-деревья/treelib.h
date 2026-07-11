#ifndef TREELIB_H
#define TREELIB_H

#include <stddef.h>
#include <stdio.h>

typedef struct AVLNode {
    char *key;
    char *value;
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
} AVLNode;

typedef struct AsciiNode {
    char *label;
    int lablen;
    int left, right;
    struct AsciiNode *leftChild, *rightChild;
} AsciiNode;

int height(const AVLNode *n);
int max(int a, int b);
AVLNode* create_node(const char *key, const char *value);
AVLNode* rotate_right(AVLNode *y);
AVLNode* rotate_left(AVLNode *x);
int get_balance(const AVLNode *n);
AVLNode* min_value_node(AVLNode* node);

AVLNode* avl_insert(AVLNode *root, const char *key, const char *value, int *err);
AVLNode* avl_delete(AVLNode *root, const char *key, int *err);
AVLNode* avl_find(const AVLNode *root, const char *key);
AVLNode* avl_find_min_greater(const AVLNode *root, const char *key);
void avl_print_preorder_upto(const AVLNode *root, const char *max_key);
void appu_for_benchmark(const AVLNode *root, const char *max_key);
void avl_free(AVLNode *root);
void print_avl_tree(AVLNode *root);

void avl_emit_simple(const AVLNode *node, FILE *f);
void avl_save_dot_simple(const AVLNode *root, const char *dot_path);
void avl_save_png_simple(const AVLNode *root, const char *dot_path, const char *png_path);

void avl_save_to_text(const AVLNode *root, const char *filename);
void avl_save_to_text_recursive(const AVLNode *root, FILE *f);
AVLNode* avl_load_from_text(AVLNode *root, const char *filename);
#endif
