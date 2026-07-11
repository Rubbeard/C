#include "treelib.h"


void freeNode(Node* node) {
    if (node == NULL) return;

    freeNode(node->left);
    freeNode(node->right);

    if (node->key != NULL) free(node->key);
    if (node->info != NULL) free(node->info);

    free(node);
}

Node* findMin(Node* node) {
    while (node && node->left != NULL)
        node = node->left;
    return node;
}

Node* findSuccessor(Node* x) {
    if (x == NULL) return NULL;
    
    Node* parent = x->parent;
    if (parent == NULL) return NULL;

    if (parent->left == x && parent->right != NULL) {
        Node* current = parent->right;
        while (current->left != NULL || current->right != NULL) {
            if (current->left != NULL)
                current = current->left;
            else
                current = current->right;
        }
        return current;
    }

    return parent;
}

Node* findPredecessor(Node* x) {
    if (x == NULL) return NULL;

    Node* parent = x->parent;
    if (x->right != NULL){
        return x->right;
    }
    if(parent == NULL){
        return NULL;
    }

    if (parent->right == x) {
        if (parent->left != NULL) {
            return parent->left;
        } else {
            if (x->right != NULL){
                return x->right;
            }
            while(parent != NULL && parent->left == NULL){
                parent = parent->parent;
            }
            if (parent == NULL){
                return NULL;
            }
            return parent->left;
        }
    }

    if (parent->left == x) {
        if (x->right != NULL){
            return x->right;
        }
        if (x->left == NULL){
            parent = parent->parent;
            if(parent == NULL){
                return NULL;
            }
            while(parent != NULL && parent->left == NULL && parent->parent->right == parent){
                parent = parent->parent;
            }

            if(parent == NULL){
                return NULL;
            }
            if (parent->left != x && parent->left != NULL){
                return parent->left;
            }
            return NULL;
        }
        return x->left;
    }

    return NULL;
}



int addNode(Tree* tree, const char* key, const unsigned int* info) {
    if (tree == NULL || key == NULL || info == NULL)
        return ERROR_INVALID_PARAMS;

    Node* current = tree->head;
    Node* parent = NULL;
    int cmp = 0;

    while (current != NULL) {
        cmp = strcmp(key, current->key);
        if (cmp == 0) return ERROR_DUPLICATE;
        parent = current;
        if (cmp < 0)
            current = current->left;
        else
            current = current->right;
    }

    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) return ERROR_MEMORY;

    newNode->key = strdup(key);
    if (!newNode->key) {
        free(newNode);
        return ERROR_MEMORY;
    }

    newNode->info = malloc(sizeof(unsigned int));
    if (!newNode->info) {
        free(newNode->key);
        free(newNode);
        return ERROR_MEMORY;
    }

    *(newNode->info) = *info;
    newNode->left = newNode->right = NULL;
    newNode->parent = parent;
    newNode->next = NULL;

    if (parent == NULL)
        tree->head = newNode;
    else {
        if (cmp < 0)
            parent->left = newNode;
        else
            parent->right = newNode;
    }

    Node* succ = findSuccessor(newNode);
    newNode->next = succ;

    Node* pred = findPredecessor(newNode);
    if (pred != NULL)
        pred->next = newNode;

    return SUCCESS;
}


int removeNodeByKey(Tree* tree, const char* key) {
    if (tree == NULL || key == NULL)
        return ERROR_INVALID_PARAMS;

    Node* z = tree->head;
    while (z != NULL) {
        int cmp = strcmp(key, z->key);
        if (cmp == 0) break;
        if (cmp < 0)
            z = z->left;
        else
            z = z->right;
    }

    if (z == NULL) return ERROR_KEY_NOT_FOUND;

    Node* pred = findPredecessor(z);


    if (z->left == NULL && z->right == NULL) {
        if (z->parent == NULL)
            tree->head = NULL;
        else {
            if (z == z->parent->left){
                z->parent->left = NULL;
            }
            else{
                z->parent->right = NULL;
            }
            if (pred != NULL){
                pred->next = findSuccessor(pred);
            }
        }
        free(z->info);
        free(z->key);
        z->left = NULL;
        z->right = NULL;
        z->parent = NULL;
        z->next = NULL;
        free(z);
        return SUCCESS;
    }

    if (z->left == NULL || z->right == NULL) {
        Node* child = (z->left != NULL) ? z->left : z->right;
        if (z->parent == NULL) {
            tree->head = child;
            child->parent = NULL;
        } else {
            child->parent = z->parent;
            if (z == z->parent->left)
                z->parent->left = child;
            else
                z->parent->right = child;
        }
        if (pred != NULL){
            pred->next = findSuccessor(pred);
        }
        free(z->info);
        free(z->key);
        z->left = NULL;
        z->right = NULL;
        z->parent = NULL;
        z->next = NULL;
        free(z);
        return SUCCESS;
    }

    Node* y = findMin(z->right);
    char* tempKey = strdup(y->key);
    unsigned int* tempInfo = malloc(sizeof(unsigned int));
    if (!tempKey || !tempInfo) {
        if (tempKey) free(tempKey);
        if (tempInfo) free(tempInfo);
        return ERROR_MEMORY;
    }

    *tempInfo = *(y->info);
    if (z->key) free(z->key);
    if (z->info) free(z->info);

    z->key = tempKey;
    z->info = tempInfo;

    if (y == y->parent->left)
        y->parent->left = y->right;
    else
        y->parent->right = y->right;

    if (y->right != NULL){
        y->right->parent = y->parent;
    }    
    
    z->next = findSuccessor(z);
    pred = findPredecessor(y);
    y->right = NULL;
    y->left = NULL;
    free(y->key);
    free(y->info);
    y->next = NULL;
    y->parent = NULL;
    free(y);
    pred->next = findSuccessor(pred);
    return SUCCESS;
}

void clearTree(Tree* tree) {
    if (tree == NULL) return;
    freeNode(tree->head);
    tree->head = NULL;
}

int searchByKey(Tree* tree, const char* key, unsigned int*** result, int* count) {
    if (tree == NULL || key == NULL || result == NULL || count == NULL)
        return ERROR_INVALID_PARAMS;

    Node* current = tree->head;
    while (current != NULL) {
        int cmp = strcmp(key, current->key);
        if (cmp == 0) {
            *count = 1;
            *result = malloc(sizeof(unsigned int*));
            if (*result == NULL) return ERROR_MEMORY;
            (*result)[0] = current->info;
            return SUCCESS;
        }
        if (cmp < 0)
            current = current->left;
        else
            current = current->right;
    }

    *count = 0;
    *result = NULL;
    return ERROR_KEY_NOT_FOUND;
}

char* findMaxKeyNode(Tree* tree) {
    if(tree == NULL || tree->head == NULL){
        return NULL;
    }
    Node* node = tree->head;
    while(node->right != NULL){
        node = node->right;
    }
    char* result = strdup(node->key);
    return result;
}

void printReverseOutsideRangeHelper(Node* node, char** min_key, char** max_key) {
    if (node == NULL) return;

    while(node->left != NULL){
        node = node->left;
    }
    while(node != NULL){
        if (strcmp(node->key, *min_key) < 0 || strcmp(node->key, *max_key) > 0){
            printf("Key: %s, Info: %u\n", node->key, *(node->info));
        }
        node = node->next;
    }

}

void printReverseOutsideRange(Tree* tree, char** min_key, char** max_key) {
    if (tree == NULL) return;
    printReverseOutsideRangeHelper(tree->head, min_key, max_key);
}


AsciiNode* build_ascii_tree_from_node(Node *node) {
    if (!node) return NULL;

    AsciiNode *res = (AsciiNode*)malloc(sizeof(AsciiNode));
    if (!res) return NULL;

    res->label = strdup(node->key ? node->key : "");
    res->lablen = (int)strlen(res->label);
    res->leftChild = build_ascii_tree_from_node(node->left);
    res->rightChild = build_ascii_tree_from_node(node->right);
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

int tree_height(AsciiNode *node) {
    if (!node) return 0;
    int lh = tree_height(node->leftChild);
    int rh = tree_height(node->rightChild);
    return (lh > rh ? lh : rh) + 1;
}

void print_level(AsciiNode *node, int x, int level, char *line, int lineSize) {
    if (!node) return;

    if (level == 0) {
        int start = x - node->lablen / 2;
        if (start >= 0 && start + node->lablen < lineSize)
            memcpy(line + start, node->label, node->lablen);
    } else if (level == 1) {
        if (node->leftChild) line[x - 1] = '/';
        if (node->rightChild) line[x + 1] = '\\';
    } else {
        if (node->leftChild) print_level(node->leftChild, x - 2, level - 2, line, lineSize);
        if (node->rightChild) print_level(node->rightChild, x + 2, level - 2, line, lineSize);
    }
}


void print_tree(Tree *tree) {
    if (!tree || !tree->head) {
        printf("(empty)\n");
        return;
    }

    AsciiNode *proot = build_ascii_tree_from_node(tree->head);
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


void tree_emit_simple(const Node *node, FILE *f) {
    if (!node) return;

    fprintf(f, "  \"%p\" [label=\"%s | %u\"];\n",
            (void*)node,
            node->key ? node->key : "(null)",
            node->info ? *(node->info) : 0);

    if (node->left) {
        fprintf(f, "  \"%p\" -> \"%p\";\n", (void*)node, (void*)node->left);
        tree_emit_simple(node->left, f);
    }
    if (node->right) {
        fprintf(f, "  \"%p\" -> \"%p\";\n", (void*)node, (void*)node->right);
        tree_emit_simple(node->right, f);
    }
}

void tree_save_dot_simple(const Node *root, const char *dot_path) {
    FILE *f = fopen(dot_path, "w");
    if (!f) return;

    fprintf(f, "digraph Tree {\n");
    fprintf(f, "  node [shape=record];\n");

    if (root) {
        tree_emit_simple(root, f);
    } else {
        fprintf(f, "  empty [label=\"(empty)\"];\n");
    }

    fprintf(f, "}\n");
    fclose(f);
}

void tree_save_png_simple(const Node *root, const char *dot_path, const char *png_path) {
    tree_save_dot_simple(root, dot_path);

    size_t len = strlen(dot_path) + strlen(png_path) + 32;
    char *cmd = malloc(len);
    if (!cmd) return;

    snprintf(cmd, len, "dot -Tpng \"%s\" -o \"%s\"", dot_path, png_path);
    system(cmd);

    free(cmd);
}

void tree_save_to_text_recursive(Node *root, FILE *f) {
    if (!root) return;
    fprintf(f, "%s\n%u\n", root->key ? root->key : "(null)", root->info ? *(root->info) : 0);
    tree_save_to_text_recursive(root->left, f);
    tree_save_to_text_recursive(root->right, f);
}

void tree_save_to_text(Tree *tree, const char *filename) {
    if (!tree || !filename) return;
    FILE *f = fopen(filename, "w");
    if (!f) return;
    tree_save_to_text_recursive(tree->head, f);
    fclose(f);
}


char* tree_read_line_file(FILE *f) {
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

Tree* tree_load_from_text(Tree *tree, const char *filename) {
    if (!filename) return tree;

    if (!tree) {
        tree = malloc(sizeof(Tree));
        if (!tree) return NULL;
        tree->head = NULL;
    } else {
        clearTree(tree);
        tree->head = NULL;
    }

    FILE *f = fopen(filename, "r");
    if (!f) return NULL;

    while (1) {
        char *key = tree_read_line_file(f);
        if (!key) break;

        char *info_str = tree_read_line_file(f);
        if (!info_str) {
            free(key);
            break;
        }

        unsigned int info = (unsigned int)strtoul(info_str, NULL, 10);
        int res = addNode(tree, key, &info);
        if (res == ERROR_MEMORY) {
            fprintf(stderr, "Ошибка выделения памяти при загрузке\n");
            free(key);
            free(info_str);
            clearTree(tree);
            free(tree);
            fclose(f);
            return NULL;
        }

        free(key);
        free(info_str);
    }

    fclose(f);
    return tree;
}
