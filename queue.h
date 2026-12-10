#ifndef QUEUE_H
#define QUEUE_H

/* Узел */
typedef struct Node {
    struct Node* next;
    int data;
} Node;

/* Очередь */
typedef struct {
    Node* head;
    Node* tail;
    int size;
} Queue;


void init_queue(Queue* q);
void push_queue(Queue* q, int value);
void print_queue(Queue* q);
void free_queue(Queue* q);

#endif 