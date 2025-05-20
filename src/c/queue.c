#include "function.h"
#include "adt.h"
#include "Boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void CreateQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

void enqueue(Queue *q, int value) {
    if (q->size < MAX_ANTRIAN) {
        q->rear = (q->rear + 1) % MAX_ANTRIAN;
        q->data[q->rear] = value;
        q->size++;
    }
}

int isEmptyQueue(Queue *q) {
    return q->size == 0;
}

int getQueueElement(Queue *q, int index) {
    if (index >= 0 && index < q->size) {
        return q->data[(q->front + index) % MAX_ANTRIAN];
    }
    return -1;  
}
