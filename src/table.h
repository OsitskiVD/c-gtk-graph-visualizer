#ifndef TABLE_H
#define TABLE_H

// Структура данных для хранения таблиц инцидентности
typedef struct {
    int start;
    int rows;  // n
    int cols;  // R
    int **table;
} table_t;

#endif

