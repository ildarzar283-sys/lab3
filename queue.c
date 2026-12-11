#include "queue.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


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

/* Выводит элементы очереди через пробел в поток out и в конце ставит \n */
int save_queue_line(Queue* q, FILE* out) {
    if (q == NULL || out == NULL) return -1;

    Node* current = q->head;
    while (current != NULL) {
        fprintf(out, "%d", current->data);
        if (current->next != NULL) {
            fputc(' ', out);
        }
        current = current->next;
    }
    
    fputc('\n', out);
    return 0;
}

/* Загрузка строки в очередь */
void load_queue_from_line(Queue* q, char* line) {
    init_queue(q);

    char *endptr = NULL;
    char* token = strtok(line, " \t\r\n"); // режет строку на токены

    while (token != NULL) {
        errno = 0;
        long num = strtol(token, &endptr, 10); // переводит токен в число
        if (endptr != token && *endptr == '\0' && errno == 0) {
            push_queue(q, (int)num); 
        }
        token = strtok(NULL, " \t\r\n"); // следующий токен
    }
}
