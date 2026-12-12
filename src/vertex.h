#ifndef VERTEX_H
#define VERTEX_H

#include <gtk/gtk.h>

// Структура данных вершин
typedef struct {
    int init;
    int name;
    gdouble x, y;
    gdouble parent_angle;
} vertex_t;

#endif