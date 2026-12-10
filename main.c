#include "queue.h"
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    Queue q;
    init_queue(&q);

    push_queue(&q, 8);
    push_queue(&q, 9);
    push_queue(&q, 10);

    print_queue(&q);

    return 0;
}