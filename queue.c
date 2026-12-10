#include "queue.h"
#include <stdlib.h>
#include <stdio.h>


/* Добавление элемента в конец */
void push_queue(Queue* q, int value) {
    Node* new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Не удалось выделить память\n");
    } else {
        new_node->data = value;
        new_node->next = NULL;

        if (q->head == NULL) {
            q->tail = new_node;
            q->head = new_node;
        } else {
            q->tail->next = new_node;
            q->tail = new_node;
        }
        q->size = q->size+1;
    }
}

/* Обнуляет указатели */
void init_queue(Queue* q){
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

/* Обнуление очереди и освобождение выделеной памяти */
void free_queue(Queue* q) {
    Node* current = q->head;
    while (current != NULL) {
        Node* next_node = current->next;
        free(current);
        current = next_node;
    }
    init_queue(q);
}

/* Вывод всей очереди */
void print_queue(Queue* q) {
    if (q->head == NULL || q->tail == NULL || q->size == 0) {
        printf("Последовательность пустая");
    } else {
        Node* current = q->head;
        while (current != NULL) {
            printf("%d ", current->data);
            current = current->next;
        }
    }
    printf("\n");
}