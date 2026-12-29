#include "sort.h"


/* Сортировка прямым выбором*/
void selection_sort_queue(Queue* q, Queue* s) {
    if (s == NULL || isEmpty(q)) {
        return;
    }

    Queue tmp;
    init_queue(&tmp);

    while (!isEmpty(q)) {
        int min;
        int value;
        peek_queue(q, &min);

        while (!isEmpty(q)) {
            pop_queue(q, &value);
            if (value < min) {
                min = value;
            }
            push_queue(&tmp, value);
        }

        while (!isEmpty(&tmp)) {
            pop_queue(&tmp, &value);
            if (value == min) {
                push_queue(s, value);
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
    if (isEmpty(q)) {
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