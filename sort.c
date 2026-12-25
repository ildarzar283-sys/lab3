#include "sort.h"


/* Сортировка прямым выбором*/
void selection_sort_queue(Queue* q, Queue* s) {
    if (!q || !s || !q->head) {
        return;
    }

    while (q->head != NULL) {
        int min = q->head->data;
        int n = 0;

        for (Node* j = q->head; j != NULL; j = j->next) {
            if (j->data < min){
                min = j->data;
            }
            n++;
        }

        for (int m = 0; m < n; m++) {
            int value;
            pop_queue(q, &value);
            if (value == min) {
                push_queue(s, min);
            } else {
                push_queue(q, value);
            }
        }
    }
}

/* Переносит все элементы из src в конец dst (src становится пустой) */
static void move_all(Queue* dst, Queue* src) {
    int value;
    while (pop_queue(src, &value) == 0) {
        push_queue(dst, value);
    }
}

/* Быстрая сортировка Хоара на очередях: pivot, разбиение, рекурсия */
void sort_queue_hoare(Queue* q) {
    if (!q || q->head == NULL || q->head->next == NULL) {
        return;
    }

    int pivot;
    pop_queue(q, &pivot);

    Queue less, equal, more;
    init_queue(&less);
    init_queue(&equal);
    init_queue(&more);

    push_queue(&equal, pivot);

    int value;
    while (pop_queue(q, &value) == 0) {
        if (value < pivot) {
            push_queue(&less, value);
        } else if (value > pivot) {
            push_queue(&more, value);
        } else {
            push_queue(&equal, value);
        }
    }

    sort_queue_hoare(&less);
    sort_queue_hoare(&more);

    move_all(q, &less);
    move_all(q, &equal);
    move_all(q, &more);
}