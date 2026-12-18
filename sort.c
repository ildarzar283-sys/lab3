#include "sort.h"


/* Сортировка прямым выбором*/
void selection_sort_queue(Queue* q, Queue* s) {
    if (!q || !s || !q->head) {
        return;
    }

    while (q->size > 0) {
        int min = q->head->data;
        for (Node* j = q->head; j != NULL; j = j->next) {
            if (j->data < min) min = j->data;
        }

        int n = q->size;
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