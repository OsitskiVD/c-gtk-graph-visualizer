#include "draw.h"

#include <math.h>
#include <gtk/gtk.h>
#include "vertex.h"
#include "const.h"

// Отрисовка веришны
void draw_vertex(cairo_t *cr, gdouble x, gdouble y, int name, gdouble saturation) {

    // Создаём путь круга
    cairo_arc(cr, x, y, VERTEX_RADIUS, 0, 2 * G_PI);

    // Заполняем круг (полупрозрачный синий)
    cairo_set_source_rgba(cr, 0.0, 0.0, 1.0, SATURATION*saturation);
    cairo_fill(cr);

    // Создаём путь круга для обводки
    cairo_arc(cr, x, y, VERTEX_RADIUS, 0, 2 * G_PI);
    
    // Обводим контур (синий)
    cairo_set_source_rgba(cr, 0.0, 0.0, 1.0, saturation);
    cairo_set_line_width(cr, 2.0);
    cairo_stroke(cr);
    
    // Форматируем номер вершины в строку
    char buffer[32];  // Создаем буфер для строки
    snprintf(buffer, sizeof(buffer), "%d", name);

    // Характеристики текста (черный)
    cairo_set_source_rgba(cr, 0, 0, 0, saturation);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 12.0);

    // Выводим текст
    cairo_move_to(cr, x, y);
    cairo_show_text(cr, buffer);
}

// Отрисовка текста (красный)
void draw_edge_weight(cairo_t *cr, gdouble x, gdouble y, int weight, gdouble saturation) {
    // Форматируем номер ребра в строку
    char buffer[32];  // Создаем буфер для строки
    snprintf(buffer, sizeof(buffer), "%d", weight);

    // Характеристики текста (красный)
    cairo_set_source_rgba(cr, 1, 0, 0, saturation);
    cairo_select_font_face(cr, "Sans", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
    cairo_set_font_size(cr, 12.0);

    // Выводим текст
    cairo_move_to(cr, x, y);
    cairo_show_text(cr, buffer);
}

// Отрисовка одного кратного ребра
void draw_arc(cairo_t *cr, gdouble x1, gdouble y1, gdouble x2, gdouble y2, gdouble x3, gdouble y3, int weight, gdouble saturation) {
    
    // Середина 1-3
    gdouble xm13 = (x1+x3)/2;
    gdouble ym13 = (y1+y3)/2;

    // Перпендикуляр для 1-3
    gdouble xn13 = (y1 - y3);
    gdouble yn13 = (x3 - x1);

    // Середина 2-3
    gdouble xm23 = (x2+x3)/2;
    gdouble ym23 = (y2+y3)/2;

    // Перпендикуляр для 2-3
    gdouble xn23 = (y2 - y3);
    gdouble yn23 = (x3 - x2);

    // Коэф до центра (методом Крамера)

    // СЛАУ для пересечения двух прямых
    // xm13 + k1*xn13 = xm23 + k2*xn23
    // ym13 + k1*yn13 = ym23 + k2*yn23
    // Определитель системы (векторное произведение нормалей)
    gdouble det = xn13 * (-yn23) - yn13 * (-xn23); 

    // Находим коэффициент k1 (решаем СЛАУ)
    gdouble k1 = ((xm23 - xm13) * (-yn23) - (ym23 - ym13) * (-xn23)) / det;

    // Центр
    gdouble xc = xm13 + k1 * xn13;
    gdouble yc = ym13 + k1 * yn13;

    // Радиус
    gdouble r = hypot(xc - x3, yc - y3);

    // Угол начала и конца дуги
    gdouble a = atan2(y1 - yc, x1 - xc);
    gdouble b = atan2(y2 - yc, x2 - xc);

    // Разность углов
    gdouble diff = b - a;

    // Нормализуем разность в диапазоне [-PI, PI]
    while (diff < -G_PI) diff += 2 * G_PI;
    while (diff > G_PI) diff -= 2 * G_PI;

    // Рисуем дугу
    cairo_move_to(cr, x1, y1);
    if (diff < 0)
        cairo_arc_negative(cr, xc, yc, r, a, b);
    else
        cairo_arc(cr, xc, yc, r, a, b);

    // Обводим контур (синий)
    cairo_set_source_rgba(cr, 0.0, 0.0, 1.0, saturation);
    cairo_set_line_width(cr, 2.0);
    cairo_stroke(cr);

    // Пишем вес
    draw_edge_weight(cr, x3, y3, weight, saturation);

}

// Отрисовка ребра
// Первое ребро весомое
void draw_edge(cairo_t *cr, gdouble x1, gdouble y1, gdouble x2, gdouble y2, int *weights_array, int count, gdouble saturation) {

    int flag = 0;

    if(count%2){
        // Нечетную посередине

        // Контур ребра (синий)
        cairo_set_source_rgba(cr, 0.0, 0.0, 1.0, saturation);
        cairo_set_line_width(cr, 2.0);

        // Рисуем ребро
        cairo_move_to(cr, x1, y1);
        cairo_line_to(cr, x2, y2);
        cairo_stroke(cr);
        
        // Пишем вес
        if(weights_array)
            draw_edge_weight(cr, (x1+x2)/2, (y1+y2)/2, weights_array[0], saturation);

        flag = 1; // Чётно
        saturation = SATURATION;

    }
    // Середина 1-2
    gdouble xm = (x1+x2)/2;
    gdouble ym = (y1+y2)/2;

    // Вектор перпендикуляр + нормированный для 1-2
    gdouble xn = (y1 - y2) / hypot(x2 - x1, y2 - y1) * EDGE_DEVIATION;
    gdouble yn = (x2 - x1) / hypot(x2 - x1, y2 - y1) * EDGE_DEVIATION;

    // Перебор всех кратных ребер
    for(int i = 0; i<count-flag; i++){   
        draw_arc(cr, x1, y1, x2, y2, xm + xn * (i+1), ym + yn * (i+1), weights_array[i+flag], saturation); // 1 обход возможен 1
        draw_arc(cr, x1, y1, x2, y2, xm - xn * (i+1), ym - yn * (i+1), weights_array[i+flag+1], SATURATION);
        i++;
    }
}

// Отрисовка зацикливающего ребра
void draw_cycle(cairo_t *cr, vertex_t vertex1, vertex_t vertex2, int *weights_array, int count, gdouble saturation) {

    // Разности координат
    gdouble dx = vertex2.x - vertex1.x;
    gdouble dy = vertex2.y - vertex1.y;

    // Расстояние
    gdouble len = hypot(dx, dy);

    // Смещение
    gdouble off_x = (dx * VERTEX_RADIUS) / len;
    gdouble off_y = (dy * VERTEX_RADIUS) / len;

    // Рисуем ребро
    draw_edge(cr, vertex1.x + off_x, vertex1.y + off_y, vertex2.x - off_x, vertex2.y - off_y, weights_array, count, saturation);
}

// Отрисовка петли
void draw_loop(cairo_t *cr, int x, int y, gdouble angle, gdouble angle2, int weight, gdouble saturation) {

    // Начальная точка (на окружности круга)
    gdouble x1 = x + VERTEX_RADIUS * cos(angle);
    gdouble y1 = y + VERTEX_RADIUS * sin(angle);

    // Конечная точка (на расстоянии l/2 от окружности)
    gdouble x2 = x + (VERTEX_RADIUS + EDGE_LENGTH/2) * cos(angle);
    gdouble y2 = y + (VERTEX_RADIUS + EDGE_LENGTH/2) * sin(angle);
    
    // 2 Начальная точка (на окружности круга)
    gdouble x12 = x + VERTEX_RADIUS * cos(angle2);
    gdouble y12 = y + VERTEX_RADIUS * sin(angle2);

    // 2 Конечная точка (на расстоянии l/2 от окружности)
    gdouble x22 = x + (VERTEX_RADIUS + EDGE_LENGTH/2) * cos(angle2);
    gdouble y22 = y + (VERTEX_RADIUS + EDGE_LENGTH/2) * sin(angle2);

    // Рисуем 2 полуребра
    draw_edge(cr, x1, y1, x2, y2, NULL, 1, SATURATION);
    draw_edge(cr, x12, y12, x22, y22, NULL, 1, SATURATION);
    
    // Рисуем петлю

    // Вектор
    gdouble xv = x2 - x;
    gdouble yv = y2 - y;

    // Длина вектора
    gdouble len = VERTEX_RADIUS + EDGE_LENGTH/2;

    // Контрольный угол
    gdouble a = angle2 - angle;

    // Длина от центра вершины до центра дуги
    gdouble D = len/cos(a/2);

    // Радиус
    gdouble r = len * tan(a/2);

    // Центр
    gdouble xc = x + D * cos(angle + a/2);
    gdouble yc = y + D * sin(angle + a/2);

    // Угол начала петли
    gdouble b = atan2(y2 - yc, x2 - xc);

    // Создаём путь дуги для обводки
    cairo_arc(cr, xc, yc, r, b, b+a+G_PI);

    // Обводим контур (синий)
    cairo_set_source_rgba(cr, 0.0, 0.0, 1.0, saturation);
    cairo_set_line_width(cr, 2.0);
    cairo_stroke(cr);

    // Пишем вес
    draw_edge_weight(cr, xc, yc, weight, 0.5);

}