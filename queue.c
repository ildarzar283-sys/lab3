#include "queue.h"


/* Добавление элемента в конец */
void push_queue(Queue* q, int value) {
    if (!q) return;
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
    }
}

/* Удаление элемента из начала очереди */
int pop_queue(Queue* q, int* out_value) {
    if (!q || q->head == NULL) {
        return -1;
    }

    Node* old_head = q->head;
    if (out_value != NULL) {
        *out_value = old_head->data;
    }

    q->head = old_head->next;
    free(old_head);

    if (q->head == NULL) {
        q->tail = NULL;
    }
    return 0;
}

/* Обнуляет указатели */
void init_queue(Queue* q){
    q->head = NULL;
    q->tail = NULL;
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
    if (!q) return;
    if (q->head == NULL || q->tail == NULL) {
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

/* Сохраняет очередь в файл */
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
    char *token = strtok(line, " \t\r\n"); // режет строку на токены

    while (token != NULL) {
        errno = 0;
        long num = strtol(token, &endptr, 10); // переводит токен в число
        if (endptr != token && *endptr == '\0' && errno == 0) {
            push_queue(q, (int)num); 
        }
        token = strtok(NULL, " \t\r\n"); // следующий токен
    }
}

/* Читает строку любой длины, вызывающий делает free */
char* read_line(FILE* in) {
    char chunk[64];
    char* line = NULL;
    size_t len = 0;

    while (fgets(chunk, sizeof(chunk), in) != NULL) {
        size_t part = strlen(chunk);
        char* tmp = realloc(line, len + part + 1);
        if (tmp == NULL) {
            free(line);
            return NULL;
        }
        line = tmp;
        memcpy(line + len, chunk, part + 1);
        len += part;
        if (len > 0 && line[len - 1] == '\n') {
            break;
        }
    }
    return line;
}

/* Читает последовательность из консоли и загружает её в очередь */
void read_sequence(Queue* q) {
    init_queue(q);

    char* line = read_line(stdin);
    if (line == NULL) {
        return;
    }

    int* arr = NULL;
    int count = 0;    // сколько чисел уже лежит
    int capacity = 0; // на сколько чисел есть место
    char* endptr = NULL;

    char* token = strtok(line, " \t\r\n");
    while (token != NULL) {
        errno = 0;
        long num = strtol(token, &endptr, 10);
        if (endptr != token && *endptr == '\0' && errno == 0) {
            if (count == capacity) {
                int new_capacity = capacity == 0 ? 8 : capacity * 2;
                int* tmp = realloc(arr, new_capacity * sizeof(int));
                if (tmp == NULL) {
                    fprintf(stderr, "Не удалось выделить память\n");
                    free(arr);
                    free(line);
                    return;
                }
                arr = tmp;
                capacity = new_capacity;
            }
            arr[count] = (int)num;
            count++;
        }
        token = strtok(NULL, " \t\r\n");
    }

    for (int i = 0; i < count; i++) {
        push_queue(q, arr[i]);
    }

    free(arr);
    free(line);
}

/* Создает копию очереди */
void copy_queue(Queue* src, Queue* dst) {
    init_queue(dst);
    for (Node* cur = src->head; cur != NULL; cur = cur->next) {
        push_queue(dst, cur->data);
    }
}

/* Смотрит не пустая ли очередь */
int isEmpty(Queue* q) {
    return q == NULL || q->head == NULL;
}

/* Возвращает первый элемент без удаления */
int peek_queue(Queue* q, int* out_value) {
    if (isEmpty(q) || out_value == NULL) {
        return -1;
    }
    *out_value = q->head->data;
    return 0;
}