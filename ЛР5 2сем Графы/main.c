#include "logic.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    Graph* graph = create_graph();
    if (!graph) {
        fprintf(stderr, "Failed to create graph\n");
        return -1;
    }

    int choice = 0;
    while (1) {
        print_menu();
        char sym;
        int suc = scanf("%d%c", &choice, &sym);
        if (suc == EOF) break;
        if (suc != 2 || sym != '\n') {
            fprintf(stderr, "Invalid input\n");
            scanf("%*[^\n]%*c");
            continue;
        }

        int res = 0;
        switch (choice) {
            case 1: res = add_person(graph); break;
            case 2: res = add_relationship(graph); break;
            case 3: res = find_connections(graph); break;
            case 4: res = find_shortest_path(graph); break;
            case 5: res = find_friend_groups(graph); break;
            case 6: destroy_graph(graph); return 0;
            case 7: res = remove_relationship(graph); break;
            case 8: print_adjacency_list(graph); break;
            case 9: res = remove_person(graph); break;
            case 10:
                graph_save_png_simple(graph, "graph.dot", "graph.png");
                printf("Граф сохранён в PNG.\n");
                break;
            default: fprintf(stderr, "Invalid choice\n");
        }
        if (res == -1) {
            destroy_graph(graph);
            return -1;
        }
    }

    destroy_graph(graph);
    return -1;
}
