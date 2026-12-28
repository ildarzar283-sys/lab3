#include "benchmark.h"
#include "sort.h"
#include <stdio.h>
#include <time.h>


int count_nodes(Queue* q) {
    int count = 0;
    for (Node* p = q->head; p != NULL; p = p->next) {
        count++;
    }
    return count;
}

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
    Queue in[BENCHMARK_RUNS];
    Queue out[BENCHMARK_RUNS];

    for (int i = 0; i < BENCHMARK_RUNS; i++) {
        copy_queue(base, &in[i]);
        init_queue(&out[i]);
    }

    clock_t start = clock();
    for (int i = 0; i < BENCHMARK_RUNS; i++) {
        selection_sort_queue(&in[i], &out[i]);
    }
    clock_t end = clock();

    int ok = 1;
    int n = count_nodes(base);
    for (int i = 0; i < BENCHMARK_RUNS; i++) {
        if (count_nodes(&out[i]) != n || !is_sorted_queue(&out[i])) {
            ok = 0;
        }
    }

    free_all(in, BENCHMARK_RUNS);
    free_all(out, BENCHMARK_RUNS);

    if (!ok) {
        return -1.0;
    }
    return ((double)(end - start) / CLOCKS_PER_SEC) / BENCHMARK_RUNS;
}

/* Среднее время Хоара за BENCH_RUNS кругов, -1.0 при ошибке */
double time_hoare(Queue* base) {
    Queue in[BENCHMARK_RUNS];

    for (int i = 0; i < BENCHMARK_RUNS; i++) {
        copy_queue(base, &in[i]);
    }

    clock_t start = clock();
    for (int i = 0; i < BENCHMARK_RUNS; i++) {
        sort_queue_hoare(&in[i]);
    }
    clock_t end = clock();

    int ok = 1;
    int n = count_nodes(base);
    for (int i = 0; i < BENCHMARK_RUNS; i++) {
        if (count_nodes(&in[i]) != n || !is_sorted_queue(&in[i])) {
            ok = 0;
        }
    }

    free_all(in, BENCHMARK_RUNS);

    if (!ok) {
        return -1.0;
    }
    return ((double)(end - start) / CLOCKS_PER_SEC) / BENCHMARK_RUNS;
}

int benchmark_file(char* filename, BenchmarkResult* res) {
    Queue base;

    if (read_file_to_queue(filename, &base) != 0) {
        return -1;
    }
    if (base.head == NULL) {
        free_queue(&base);
        return -2;
    }

    res->n = count_nodes(&base);
    res->selection = time_selection(&base);
    res->hoare = time_hoare(&base);

    free_queue(&base);

    if (res->selection < 0 || res->hoare < 0) {
        return -3;
    }
    return 0;
}