#include "glib.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INITIAL_CAPACITY 10
#define MAX_WEIGHT 10
#define MIN_WEIGHT -10

Graph* create_graph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) return NULL;
    
    graph->nodes = (Node**)malloc(INITIAL_CAPACITY * sizeof(Node*));
    if (!graph->nodes) {
        free(graph);
        return NULL;
    }
    
    graph->count = 0;
    graph->capacity = INITIAL_CAPACITY;
    return graph;
}

void destroy_graph(Graph* graph) {
    if (!graph) return;
    
    for (int i = 0; i < graph->count; i++) {
        Node* node = graph->nodes[i];
        Edge* edge = node->edges;
        while (edge) {
            Edge* next = edge->next;
            free(edge);
            edge = next;
        }
        free(node->name);
        free(node);
    }
    free(graph->nodes);
    free(graph);
}

int add_node(Graph* graph, const char* name) {
    if (!graph || !name) return -1;
    
    for (int i = 0; i < graph->count; i++) {
        if (strcmp(graph->nodes[i]->name, name) == 0) {
            return -1;
        }
    }
    
    if (graph->count >= graph->capacity) {
        int new_capacity = graph->capacity * 2;
        Node** new_nodes = (Node**)realloc(graph->nodes, new_capacity * sizeof(Node*));
        if (!new_nodes) return -1;
        
        graph->nodes = new_nodes;
        graph->capacity = new_capacity;
    }
    
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) return -1;
    
    node->name = strdup(name);
    if (!node->name) {
        free(node);
        return -1;
    }
    
    node->edges = NULL;
    node->visited = 0;
    node->distance = INT_MAX;
    node->prev = NULL;
    
    graph->nodes[graph->count++] = node;
    return 0;
}

int add_edge(Graph* graph, const char* from, const char* to, int weight) {
    if (!graph || !from || !to || weight < MIN_WEIGHT || weight > MAX_WEIGHT) {
        return -1;
    }

    Node* from_node = find_node(graph, from);
    Node* to_node = find_node(graph, to);
    if (!from_node || !to_node) return -1;

    Edge* edge = from_node->edges;
    while (edge) {
        if (edge->target == to_node) {
            edge->weight = weight;
            return 0;
        }
        edge = edge->next;
    }

    Edge* new_edge = (Edge*)malloc(sizeof(Edge));
    if (!new_edge) return -1;

    new_edge->target = to_node;
    new_edge->weight = weight;
    new_edge->next = from_node->edges;
    from_node->edges = new_edge;

    return 0;
}


Node* find_node(Graph* graph, const char* name) {
    if (!graph || !name) return NULL;
    
    for (int i = 0; i < graph->count; i++) {
        if (strcmp(graph->nodes[i]->name, name) == 0) {
            return graph->nodes[i];
        }
    }
    return NULL;
}

void dfs_recursive(Node* node, int depth, int max_depth, char*** result, int* count) {
    if (depth > max_depth || !node) return;
    node->visited = 1;
    for (Edge* edge = node->edges; edge; edge = edge->next) {
        if (!edge->target->visited) {
            (*count)++;
            char** tmp = (char**)realloc(*result, (*count) * sizeof(char*));
            if (!tmp) {
                (*count)--;
                return;
            }
            *result = tmp;
            (*result)[*count - 1] = strdup(edge->target->name);
            if (!(*result)[*count - 1]) {
                (*count)--;
                return;
            }
            dfs_recursive(edge->target, depth + 1, max_depth, result, count);
        }
    }
}

char** dfs_with_depth(Graph* graph, Node* start, int max_depth, int* count) {
    if (!graph || !start || max_depth < 0) return NULL;

    for (int i = 0; i < graph->count; i++) {
        graph->nodes[i]->visited = 0;
    }

    *count = 1;
    char** result = (char**)malloc(sizeof(char*));
    if (!result) return NULL;

    result[0] = strdup(start->name);
    if (!result[0]) {
        free(result);
        return NULL;
    }

    dfs_recursive(start, 0, max_depth, &result, count);
    return result;
}

char** shortest_positive_path(Graph* graph, Node* start, Node* end, int* path_length) {
    if (!graph || !start || !end) return NULL;
    
    Node** queue = (Node**)malloc(graph->count * sizeof(Node*));
    if (!queue) return NULL;
    int z = 1;
    for (int i = 0; i < graph->count; i++) {
        if(graph->nodes[i] != start){
            graph->nodes[i]->distance = INT_MAX;
            graph->nodes[i]->prev = NULL;
            queue[z++] = graph->nodes[i];
        }
        else{
            graph->nodes[i]->distance = 0;
            graph->nodes[i]->prev = NULL;
            queue[0] = graph->nodes[i];
        }
    }
    int q_size = graph->count;
    int k = 0;
    while (q_size > 0) {
        Node* current = queue[k];
        queue[k] = NULL;
        q_size -= 1;
        for (Edge* edge = current->edges; edge; edge = edge->next) {
            if (edge->weight > 0) {
                int new_distance = edge->weight + current->distance;
                if (new_distance < edge->target->distance) {
                    edge->target->distance = new_distance;
                    edge->target->prev = current;
                }
            }
            else{
                fprintf(stderr, "Невозможно найти кратчайший путь, т.к в графе есть неположительные связи\n");
                free(queue);
                return NULL;
            }
            int qs = graph->count - 1;
            while(qs - 1 > k && queue[qs] != edge->target){
                qs -= 1;
            }
            while(qs - 1 > k && queue[qs]->distance < queue[qs - 1]->distance){
                Node* tmp = queue[qs - 1];
                queue[qs - 1] = queue[qs];
                queue[qs] = tmp;
                qs -= 1;
            }

        }
        k++;
    }
    
    if (end->distance == INT_MAX) {
        free(queue);
        return NULL;
    }
    char **path = NULL;
    *path_length += 1;
    path = realloc(path, (*path_length) * sizeof(char*));
    Node* current = end;
    path[*path_length - 1] = strdup(end->name);
    while(current != start){
        current = current->prev;
        *path_length += 1;
        path = realloc(path, (*path_length) * sizeof(char*));
        path[*path_length - 1] = strdup(current->name);
    }
    free(queue);
    return path;
}

int get_node_index(Graph* graph, Node* node) {
    for (int i = 0; i < graph->count; i++) {
        if (graph->nodes[i] == node) return i;
    }
    return -1;
}

void dfs_forward(Node* node, int* visited, Node** stack, int* stack_size, Graph* graph) {
    int idx = get_node_index(graph, node);
    if (visited[idx]) return;
    visited[idx] = 1;

    for (Edge* edge = node->edges; edge; edge = edge->next) {
        if (edge->weight > 0) {
            dfs_forward(edge->target, visited, stack, stack_size, graph);
        }
    }
    stack[(*stack_size)++] = node;
}

void dfs_backward(Node* node, int* visited, char** component, int* size, Graph* graph) {
    int idx = get_node_index(graph, node);
    if (visited[idx]) return;
    visited[idx] = 1;

    component[(*size)] = strdup(node->name);
    if (!component[(*size)]) return;
    (*size)++;

    for (int i = 0; i < graph->count; i++) {
        Node* other = graph->nodes[i];
        for (Edge* edge = other->edges; edge; edge = edge->next) {
            if (edge->weight > 0 && edge->target == node) {
                dfs_backward(other, visited, component, size, graph);
            }
        }
    }
}

Component* find_positive_components(Graph* graph, int* component_count) {
    if (!graph || graph->count == 0) {
        *component_count = 0;
        return NULL;
    }

    int* visited = (int*)calloc(graph->count, sizeof(int));
    if (!visited) return NULL;

    Node** stack = (Node**)malloc(graph->count * sizeof(Node*));
    if (!stack) {
        free(visited);
        return NULL;
    }
    int stack_size = 0;

    for (int i = 0; i < graph->count; i++) {
        if (!visited[i]) {
            dfs_forward(graph->nodes[i], visited, stack, &stack_size, graph);
        }
    }

    memset(visited, 0, graph->count * sizeof(int));
    Component* components = (Component*)malloc(graph->count * sizeof(Component));
    if (!components) {
        free(visited);
        free(stack);
        return NULL;
    }

    *component_count = 0;
    for (int i = stack_size - 1; i >= 0; i--) {
        int idx = get_node_index(graph, stack[i]);
        if (!visited[idx]) {
            char** component = (char**)malloc(graph->count * sizeof(char*));
            if (!component) continue;
            int size = 0;
            dfs_backward(stack[i], visited, component, &size, graph);
            components[*component_count].names = component;
            components[*component_count].size = size;
            (*component_count)++;
        }
    }

    free(visited);
    free(stack);
    return components;
}

int remove_edge(Graph* graph, const char* from, const char* to) {
    if (!graph || !from || !to) return -1;

    Node* from_node = find_node(graph, from);
    Node* to_node = find_node(graph, to);
    if (!from_node || !to_node) return -1;

    Edge* prev = NULL;
    Edge* edge = from_node->edges;

    while (edge) {
        if (edge->target == to_node) {
            if (prev) {
                prev->next = edge->next;
            } else {
                from_node->edges = edge->next;
            }
            free(edge);
            return 0;
        }
        prev = edge;
        edge = edge->next;
    }
    return -1;
}

int remove_node(Graph* graph, const char* name) {
    if (!graph || !name) return -1;

    Node* node = find_node(graph, name);
    if (!node) return -1;

    for (int i = 0; i < graph->count; i++) {
        Edge* prev = NULL;
        Edge* edge = graph->nodes[i]->edges;
        while (edge) {
            if (edge->target == node) {
                if (prev) {
                    prev->next = edge->next;
                } else {
                    graph->nodes[i]->edges = edge->next;
                }
                free(edge);
                edge = (prev ? prev->next : graph->nodes[i]->edges);
                continue;
            }
            prev = edge;
            edge = edge->next;
        }
    }


    Edge* edge = node->edges;
    while (edge) {
        Edge* next = edge->next;
        free(edge);
        edge = next;
    }


    int index = get_node_index(graph, node);
    if (index == -1) return -1;

    free(node->name);
    free(node);

    for (int i = index; i < graph->count - 1; i++) {
        graph->nodes[i] = graph->nodes[i + 1];
    }
    graph->count--;

    return 0;
}

void print_adjacency_list(Graph* graph) {
    if (!graph) return;

    printf("Списки смежности:\n");
    for (int i = 0; i < graph->count; i++) {
        Node* node = graph->nodes[i];
        printf("%s: ", node->name);
        Edge* edge = node->edges;
        while (edge) {
            printf("%s(%d) ", edge->target->name, edge->weight);
            edge = edge->next;
        }
        printf("\n");
    }
}

void graph_emit_simple(const Graph *graph, FILE *f) {
    if (!graph) return;

    for (int i = 0; i < graph->count; i++) {
        Node *n = graph->nodes[i];
        fprintf(f, "  \"%s\" [label=\"%s\"];\n", n->name, n->name);

        Edge *e = n->edges;
        while (e) {
            fprintf(f, "  \"%s\" -> \"%s\" [label=\"%d\"];\n",
                    n->name, e->target->name, e->weight);
            e = e->next;
        }
    }
}

void graph_save_dot_simple(const Graph *graph, const char *dot_path) {
    FILE *f = fopen(dot_path, "w");
    if (!f) return;

    fprintf(f, "digraph G {\n");
    fprintf(f, "  node [shape=ellipse];\n");

    if (graph && graph->count > 0) {
        graph_emit_simple(graph, f);
    } else {
        fprintf(f, "  empty [label=\"(empty)\"];\n");
    }

    fprintf(f, "}\n");
    fclose(f);
}

void graph_save_png_simple(const Graph *graph, const char *dot_path, const char *png_path) {
    graph_save_dot_simple(graph, dot_path);

    int len = (int)(strlen(dot_path) + strlen(png_path) + 32);
    char *cmd = malloc(len);
    if (!cmd) return;

    snprintf(cmd, len, "dot -Tpng \"%s\" -o \"%s\"", dot_path, png_path);
    system(cmd);

    free(cmd);
}
