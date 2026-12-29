#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* Узел */
typedef struct Node {
    struct Node* next;
    int data;
} Node;

/* Очередь */
typedef struct {
    Node* head;
    Node* tail;
} Queue;


void init_queue(Queue* q);
void push_queue(Queue* q, int value);
void print_queue(Queue* q);
void free_queue(Queue* q);
int save_queue_line(Queue* q, FILE* out);
void load_queue_from_line(Queue* q, char* line);
void read_sequence(Queue* q);
int pop_queue(Queue* q, int* out_value);
void copy_queue(Queue* q, Queue* dst);
char* read_line(FILE* in);
int isEmpty(Queue* q);
int peek_queue(Queue* q, int* out_value);


#endif 