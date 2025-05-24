#include "function.h"
#include "adt.h"
#include "Boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void createQueue(Queue *q) {
    q->idxHead = NULL;
    q->idxTail = NULL;
    q->size = 0;
}

void freeQueue(Queue *q) {
    freeLinkedListInt(q->idxHead);
    free(q->idxHead);   
    free(q->idxTail);
}

int headQueue(Queue *q) {
    if (q->idxHead != NULL) {
        return q->idxHead->infoint;
    }
    else {
        return IDX_UNDEFF;
    }
}

int tailQueue(Queue *q) {
    if (q->idxTail != NULL) {
        return q->idxTail->infoint;
    }
    else {
        return IDX_UNDEFF;
    }
}

boolean isQueueEmpty(Queue *q) {
    return q->idxHead == NULL;
}

int sizeQueue(Queue *q) {
    return q->size;
}

void enqueue(Queue *q, int value) {
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    if (isQueueEmpty(q)) {
        q->idxHead = newNode;
        q->idxTail = newNode;
    }
    else {
        q->idxTail->next = newNode;
        q->idxTail = newNode;
    }
    q->size++;
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        return IDX_UNDEFF;
    }
    else {
        LinkedListInt *temp = q->idxHead;
        int value = temp->infoint;
        q->idxHead = q->idxHead->next;
        if (q->size == 1) {
            q->idxTail = NULL;
        }
        free(temp);
        q->size--;
        return value;
    }
}

int indexofQueue(Queue *q, int value) {
    if (isQueueEmpty(q)) {
        return IDX_UNDEFF;
    }
    else {
        return indexofLinkedListInt(q->idxHead, value);
    }
}