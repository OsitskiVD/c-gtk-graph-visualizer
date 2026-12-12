#ifndef DRAW_H
#define DRAW_H

#include <gtk/gtk.h>
#include "vertex.h"

// Отрисовка веришны
void draw_vertex(cairo_t *cr, gdouble x, gdouble y, int name, gdouble saturation);

// Отрисовка текста (красный)
void draw_edge_weight(cairo_t *cr, gdouble x, gdouble y, int weight, gdouble saturation);

// Отрисовка одного кратного ребра
void draw_arc(cairo_t *cr, gdouble x1, gdouble y1, gdouble x2, gdouble y2, gdouble x3, gdouble y3, int weight, gdouble saturation);

// Отрисовка ребра
// Первое ребро весомое
void draw_edge(cairo_t *cr, gdouble x1, gdouble y1, gdouble x2, gdouble y2, int *weights_array, int count, gdouble saturation);

// Отрисовка зацикливающего ребра
void draw_cycle(cairo_t *cr, vertex_t vertex1, vertex_t vertex2, int *weights_array, int count, gdouble saturation);

// Отрисовка петли
void draw_loop(cairo_t *cr, int x, int y, gdouble angle, gdouble angle2, int weight, gdouble saturation);

#endif