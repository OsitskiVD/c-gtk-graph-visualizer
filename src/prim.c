#include "prim.h"

#include <stdio.h>

#include <stdlib.h>
#include "table.h"
#include "connect.h"
#include "const.h"

int tree_prim(table_t **graphs_array) {
    // Корневой граф (делаем копию)
    table_t graph;
    graph.rows = graphs_array[0]->rows;
    graph.cols = graphs_array[0]->cols;
    graph.table = malloc(graph.rows * sizeof(int*));
    for (int i = 0; i < graph.rows; i++) {
        graph.table[i] = malloc(graph.cols * sizeof(int));
        for (int j = 0; j < graph.cols; j++) {
            graph.table[i][j] = graphs_array[0]->table[i][j];
        }
    }
    
    table_t *weights = graphs_array[1]; // Веса
    table_t *tree = graphs_array[2]; // Дерево (результат)
    int n = graph.rows; // Кол-во вершин

    // Инициализация дерева (смежность)
    tree->rows = n;
    tree->cols = n;
    tree->table = malloc(tree->rows * sizeof(int*));
    for(int i=0; i<tree->rows; i++)
        tree->table[i] = calloc(tree->cols, sizeof(int));

    // Преобразование корневого графа в стандартную инциндентность
    for (int e = 0; e < graph.cols; e++)
        for (int i = 0; i < graph.rows; i++)
            if (graph.table[i][e])
                graph.table[i][e] = weights->table[e][0];

    // алгоритм
    int used[n]; // Флаги, вершины уже в остове
    for (int i=0; i < n; i++) used[i] = 0;
    int min_e[n]; // Минимальные веса ребер исходящих в каждую i вершину от остова
    for (int i=0; i < n; i++) min_e[i] = INF;
    int sel_e[n]; // Предок i-ой вершины
    for (int i=0; i < n; i++) sel_e[i] = -1;
    // -1
    min_e[0] = 0; // Корень дерева
    for (int i=0; i<n; i++) {
        int v = -1;
        for (int j=0; j<n; j++)
            if (!used[j] && (v == -1 || min_e[j] < min_e[v]))
                v = j;

        // Не связанн
        if (min_e[v] == INF)
            return 1;

        used[v] = 1;
        if (sel_e[v] != -1){  // Не первая
            int w = weights->table[connected_edge(&graph, v, sel_e[v])][0];
            tree->table[v][sel_e[v]] = w;
            tree->table[sel_e[v]][v] = w;
        }

       // Перебор ребер, инцидентных текущей вершине v
       for (int e = 0; e < graph.cols; e++) {
            // Если ребро e соединено с вершиной v
            if (graph.table[v][e]) {
                // Вторая вершинуа, в которую ведет ребро
                int to = connected_vertex(&graph, e, v);
                
                // Релаксация: улучшает ли это ребро путь до вершины 'to'
                if (to != -1 && !used[to] && graph.table[v][e] < min_e[to]) {
                    min_e[to] = graph.table[v][e];
                    sel_e[to] = v;
                }
            }
        }
    }

    return 0;
}