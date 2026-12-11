#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <stdio.h>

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
int save_queue_line(Queue* q, FILE* out);
void load_queue_from_line(Queue* q, char* line);
void read_sequence(Queue* q);

#endif 