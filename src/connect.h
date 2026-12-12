#ifndef CONNECT_H
#define CONNECT_H

#include "table.h"

int connected_vertex(table_t *graph, int edge, int vertex);
int connected_edge(table_t *graph, int vertex1, int vertex2);

#endif

