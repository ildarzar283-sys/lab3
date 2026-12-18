#ifndef SORT_H
#define SORT_H

#include "queue.h"
#include <stddef.h>
#include <stdio.h>

void selection_sort_queue(Queue* q, Queue* s);
void sort_queue_hoare(Queue* q);

#endif