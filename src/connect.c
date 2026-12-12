#include "connect.h"

#include "table.h"

// Соответствующая по инциндентности ребро
int connected_vertex(table_t *graph, int edge, int vertex) {
    for (int v=0; v < graph->rows; v++)
        if (v != vertex && graph->table[v][edge])
            return v;
    return -1;
}

// Соответствующее по инциндентности ребро
int connected_edge(table_t *graph, int vertex1, int vertex2) {
    for (int e=0; e < graph->cols; e++)
        if(graph->table[vertex1][e] && graph->table[vertex2][e])
            return e;
    return -1;
}