#include "queue.h"

ring_buffer_t *create_queue(int size) {
    ring_buffer_t *q = malloc(sizeof(ring_buffer_t));
    if (q && size > 0) {
        q->max_size = size;
        q->data = malloc(sizeof(vertex_t) * q->max_size);
        q->head = 0;
        q->tail = 0;
        q->count = 0;
    }
    return q;
}

void push(ring_buffer_t *q, int name, int x, int y, int angle) {
    if (q->count < q->max_size) {
        q->data[q->tail].name = name;
        q->data[q->tail].x = x;
        q->data[q->tail].y = y;
        q->data[q->tail].parent_angle = angle;
        q->tail = (q->tail + 1) % q->max_size;
        q->count++;
    }
}

int pop(ring_buffer_t *q, vertex_t *value) {
    if (q->count > 0) {
        *value = q->data[q->head];
        q->head = (q->head + 1) % q->max_size;
        q->count--;
        return 0;
    }
    return 1;  // Ошибка
}

void free_queue(ring_buffer_t *q) {
    if (q == NULL) return;
    if (q->data != NULL) {
        free(q->data);
    }
    free(q);
}