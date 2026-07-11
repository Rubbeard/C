#ifndef TREELIB
#define TREELIB

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char* key;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
    unsigned int* info;
    struct Node* next; 
} Node;

typedef struct Tree {
    Node* head;
} Tree;

typedef struct AsciiNode {
    char *label;
    int lablen;
    int left, right;
    struct AsciiNode *leftChild, *rightChild;
} AsciiNode;


#define ERROR_MEMORY -1
#define ERROR_DUPLICATE -2
#define ERROR_KEY_NOT_FOUND -3
#define ERROR_INVALID_PARAMS -4
#define SUCCESS 0


void clearTree(Tree* tree);
int addNode(Tree* tree, const char* key, const unsigned int* info);
int removeNodeByKey(Tree* tree, const char* key);
int searchByKey(Tree* tree, const char* key, unsigned int*** result, int* count);
void printReverseOutsideRange(Tree* tree, char** min_key, char** max_key);
char* findMaxKeyNode(Tree* tree);
void freeNode(Node* node);
Node* findMin(Node* node);
Node* findPredecessor(Node* x);
Node* findSuccessor(Node* x);
void print_tree(Tree *tree);
void tree_save_dot_simple(const Node *root, const char *dot_path);
void tree_save_png_simple(const Node *root, const char *dot_path, const char *png_path);
void tree_save_to_text_recursive(Node *root, FILE *f);
void tree_save_to_text(Tree *tree, const char *filename);
char* tree_read_line_file(FILE *f);
Tree* tree_load_from_text(Tree *tree, const char *filename);
#endif