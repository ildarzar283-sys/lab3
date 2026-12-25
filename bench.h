#ifndef BENCH_H
#define BENCH_H

#include "queue.h"

#define BENCH_RUNS 10 // Кол-во прогонов

/* Результат замера одного файла: среднее время одного круга, секунды */
typedef struct {
    int n;
    double selection;
    double hoare;
} BenchResult;

/* Читает числа из файла, гоняет обе сортировки BENCH_RUNS раз
   и записывает средние времена в res.
   Возвращает 0 при успехе, иначе:
   -1 не открылся файл, -2 в файле нет чисел,
   -3 сортировка дала неправильный результат */
int bench_file(char* filename, BenchResult* res);
int count_nodes(Queue* q);

#endif