#ifndef LOGIC_H
#define LOGIC_H

#include "glib.h"

int add_person(Graph* graph);
int add_relationship(Graph* graph);
int find_connections(Graph* graph);
int find_shortest_path(Graph* graph);
int find_friend_groups(Graph* graph);
int print_menu();
int remove_person(Graph* graph);
int remove_relationship(Graph* graph);


#endif