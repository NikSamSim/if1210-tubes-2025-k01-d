/* File     : adt_Queue.h */
/* ADT Queue untuk menyimpan antrean ID pasien dalam bentuk linked list dinamis */
/* Implementasi dalam bahasa C menggunakan pointer dan linked list integer */
/* Menyediakan operasi dasar seperti enqueue, dequeue, copy, dan manipulasi posisi */

#include "function.h"
#include "adt.h"
#include "boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. Terbentuk queue kosong, idxHead dan idxTail bernilai NULL, size = 0 */
void createQueue(Queue *q)
{
    q->idxHead = NULL;
    q->idxTail = NULL;
    q->size = 0;
}

/* ************ Predikat ************ */

/* Mengembalikan nilai elemen paling depan dari queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */
int headQueue(Queue *q)
{
    if (q->idxHead != NULL)
    {
        return q->idxHead->infoint;
    }
    else
    {
        return IDX_UNDEFF;
    }
}

/* Mengembalikan nilai elemen paling belakang dari queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */
int tailQueue(Queue *q)
{
    if (q->idxTail != NULL)
    {
        return q->idxTail->infoint;
    }
    else
    {
        return IDX_UNDEFF;
    }
}

/* Mengembalikan true jika queue kosong */
boolean isQueueEmpty(Queue *q)
{
    return q->idxHead == NULL;
}

/* Mengembalikan jumlah elemen dalam queue */
int sizeQueue(Queue *q)
{
    return q->size;
}

/* ************ Operasi Tambah/Hapus ************ */

/* Menambahkan elemen bernilai value ke bagian belakang queue */
void enqueue(Queue *q, int value)
{
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    if (isQueueEmpty(q))
    {
        q->idxHead = newNode;
        q->idxTail = newNode;
    }
    else
    {
        q->idxTail->next = newNode;
        q->idxTail = newNode;
    }
    q->size++;
}

/* Menghapus dan mengembalikan elemen di bagian depan queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */
int dequeue(Queue *q)
{
    if (isQueueEmpty(q))
    {
        return IDX_UNDEFF;
    }
    else
    {
        LinkedListInt *temp = q->idxHead;
        int value = temp->infoint;
        q->idxHead = q->idxHead->next;
        if (q->size == 1)
        {
            q->idxTail = NULL;
        }
        free(temp);
        q->size--;
        return value;
    }
}

/* ************ Operasi Lain ************ */

/* Mengembalikan indeks (0-based) dari value dalam queue */
/* Jika tidak ditemukan, mengembalikan IDX_UNDEFF */
int indexofQueue(Queue *q, int value)
{
    if (isQueueEmpty(q))
    {
        return IDX_UNDEFF;
    }
    else
    {
        return indexofLinkedListInt(q->idxHead, value);
    }
}

/* Menyalin isi queue qIn ke qOut (deep copy) */
void copyQueue(Queue qIn, Queue *qOut)
{
    qOut->idxHead = NULL;
    qOut->idxTail = NULL;
    qOut->size = 0;

    LinkedListInt *curr = qIn.idxHead;
    while (curr != NULL)
    {
        LinkedListInt *newNode = (LinkedListInt *)malloc(sizeof(LinkedListInt));
        newNode->infoint = curr->infoint;
        newNode->next = NULL;

        if (qOut->idxTail == NULL)
        {
            qOut->idxHead = newNode;
            qOut->idxTail = newNode;
        }
        else
        {
            qOut->idxTail->next = newNode;
            qOut->idxTail = newNode;
        }

        qOut->size++;

        curr = curr->next;
    }
}

/* Memindahkan elemen dengan nilai value ke posisi pertama dalam queue jika ditemukan */
void moveFirst(Queue *Q, int value)
{
    LinkedListInt *prev = NULL;
    LinkedListInt *curr = Q->idxHead;

    while (curr != NULL && curr->infoint != value)
    {
        prev = curr;
        curr = curr->next;
    }

    if (prev != NULL)
    {
        prev->next = curr->next;
        if (curr == Q->idxTail)
        {
            Q->idxTail = prev;
        }
    }

    curr->next = Q->idxHead;
    Q->idxHead = curr;
}

/* ************ Destruktor ************ */

/* I.S. Queue mungkin kosong atau terisi */
/* F.S. Semua node dalam queue dibebaskan dari memori */
void freeQueue(Queue *q)
{
    freeLinkedListInt(q->idxHead);
    free(q->idxHead);
    free(q->idxTail);
}