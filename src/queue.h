#ifndef QUEUE_H
#define QUEUE_H

#include "vertex.h"

// Очередь с кольцевым буфером
typedef struct {
    vertex_t *data;
    int head;
    int tail;
    int count;
    int max_size; // MAX Размер: n
} ring_buffer_t;

ring_buffer_t *create_queue(int size);
void push(ring_buffer_t *q, int name, int x, int y, int angle);
int pop(ring_buffer_t *q, vertex_t *value);
void free_queue(ring_buffer_t *q);

#endif