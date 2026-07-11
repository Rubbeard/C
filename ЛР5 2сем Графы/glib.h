#ifndef GLIB_H
#define GLIB_H

#include <stdlib.h>
#include <stdio.h>

typedef struct Node {
    char* name;
    struct Edge* edges;
    int visited;
    int distance;
    struct Node* prev;
} Node;

typedef struct Edge {
    struct Node* target;
    int weight;
    struct Edge* next;
} Edge;

typedef struct Graph {
    Node** nodes;
    int count;
    int capacity;
} Graph;

typedef struct Component {
    char** names;
    int size;
} Component;

Graph* create_graph();
void destroy_graph(Graph* graph);
int add_node(Graph* graph, const char* name);
int add_edge(Graph* graph, const char* from, const char* to, int weight);
Node* find_node(Graph* graph, const char* name);
char** dfs_with_depth(Graph* graph, Node* start, int max_depth, int* count);
char** shortest_positive_path(Graph* graph, Node* start, Node* end, int* path_length);
Component* find_positive_components(Graph* graph, int* component_count);
void dfs_recursive(Node* node, int depth, int max_depth, char*** result, int* count);
int remove_node(Graph* graph, const char* name);
int remove_edge(Graph* graph, const char* from, const char* to);
void print_adjacency_list(Graph* graph);
void graph_save_png_simple(const Graph *graph, const char *dot_path, const char *png_path);
void graph_save_dot_simple(const Graph *graph, const char *dot_path);
void graph_emit_simple(const Graph *graph, FILE *f);


#endif