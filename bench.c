#include "bench.h"
#include "sort.h"
#include <stdio.h>
#include <time.h>

/* Читает все числа из файла до EOF */
int read_file_to_queue(char* filename, Queue* q) {
    init_queue(q);

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        return -1;
    }

    int value;
    while (fscanf(fp, "%d", &value) == 1) {
        push_queue(q, value);
    }

    fclose(fp);
    return 0;
}

/* Проверка, что очередь неубывающая */
int is_sorted_queue(Queue* q) {
    for (Node* cur = q->head; cur != NULL && cur->next != NULL; cur = cur->next) {
        if (cur->data > cur->next->data) {
            return 0;
        }
    }
    return 1;
}

void free_all(Queue* arr, int count) {
    for (int i = 0; i < count; i++) {
        free_queue(&arr[i]);
    }
}

/* Среднее время прямого выбора за BENCH_RUNS кругов, -1.0 при ошибке */
double time_selection(Queue* base) {
    Queue in[BENCH_RUNS];
    Queue out[BENCH_RUNS];

    /* копии готовим заранее, чтобы они не попали в замер */
    for (int i = 0; i < BENCH_RUNS; i++) {
        copy_queue(base, &in[i]);
        init_queue(&out[i]);
    }

    clock_t start = clock();
    for (int i = 0; i < BENCH_RUNS; i++) {
        selection_sort_queue(&in[i], &out[i]);
    }
    clock_t end = clock();

    int ok = 1;
    for (int i = 0; i < BENCH_RUNS; i++) {
        if (out[i].size != base->size || !is_sorted_queue(&out[i])) {
            ok = 0;
        }
    }

    free_all(in, BENCH_RUNS);
    free_all(out, BENCH_RUNS);

    if (!ok) {
        return -1.0;
    }
    return ((double)(end - start) / CLOCKS_PER_SEC) / BENCH_RUNS;
}

/* Среднее время Хоара за BENCH_RUNS кругов, -1.0 при ошибке */
double time_hoare(Queue* base) {
    Queue in[BENCH_RUNS];

    for (int i = 0; i < BENCH_RUNS; i++) {
        copy_queue(base, &in[i]);
    }

    clock_t start = clock();
    for (int i = 0; i < BENCH_RUNS; i++) {
        sort_queue_hoare(&in[i]);
    }
    clock_t end = clock();

    int ok = 1;
    for (int i = 0; i < BENCH_RUNS; i++) {
        if (in[i].size != base->size || !is_sorted_queue(&in[i])) {
            ok = 0;
        }
    }

    free_all(in, BENCH_RUNS);

    if (!ok) {
        return -1.0;
    }
    return ((double)(end - start) / CLOCKS_PER_SEC) / BENCH_RUNS;
}

int bench_file(char* filename, BenchResult* res) {
    Queue base;

    if (read_file_to_queue(filename, &base) != 0) {
        return -1;
    }
    if (base.size == 0) {
        free_queue(&base);
        return -2;
    }

    res->n = base.size;
    res->selection = time_selection(&base);
    res->hoare = time_hoare(&base);

    free_queue(&base);

    if (res->selection < 0 || res->hoare < 0) {
        return -3;
    }
    return 0;
}