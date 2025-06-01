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
/* F.S. Terbentuk queue kosong, idx_head dan idx_tail bernilai NULL, size = 0 */
void createQueue(Queue *q)
{
    q->idx_head = NULL;
    q->idx_tail = NULL;
    q->size = 0;
}

/* ************ Predikat ************ */

/* Mengembalikan nilai elemen paling depan dari queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */
int headQueue(Queue *q)
{
    if (q->idx_head != NULL)
    {
        return q->idx_head->infoint;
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
    if (q->idx_tail != NULL)
    {
        return q->idx_tail->infoint;
    }
    else
    {
        return IDX_UNDEFF;
    }
}

/* Mengembalikan true jika queue kosong */
boolean isQueueEmpty(Queue *q)
{
    return q->idx_head == NULL;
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
    LinkedListInt *new_node;
    createLinkedListInt(&new_node, value);
    if (isQueueEmpty(q))
    {
        q->idx_head = new_node;
        q->idx_tail = new_node;
    }
    else
    {
        q->idx_tail->next = new_node;
        q->idx_tail = new_node;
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
        LinkedListInt *temp = q->idx_head;
        int value = temp->infoint;
        q->idx_head = q->idx_head->next;
        if (q->size == 1)
        {
            q->idx_tail = NULL;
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
        return indexofLinkedListInt(q->idx_head, value);
    }
}

/* Menyalin isi queue q_in ke q_out (deep copy) */
void copyQueue(Queue q_in, Queue *q_out)
{
    q_out->idx_head = NULL;
    q_out->idx_tail = NULL;
    q_out->size = 0;

    LinkedListInt *curr = q_in.idx_head;
    while (curr != NULL)
    {
        LinkedListInt *new_node = (LinkedListInt *)malloc(sizeof(LinkedListInt));
        new_node->infoint = curr->infoint;
        new_node->next = NULL;

        if (q_out->idx_tail == NULL)
        {
            q_out->idx_head = new_node;
            q_out->idx_tail = new_node;
        }
        else
        {
            q_out->idx_tail->next = new_node;
            q_out->idx_tail = new_node;
        }

        q_out->size++;

        curr = curr->next;
    }
}

/* Memindahkan elemen dengan nilai value ke posisi pertama dalam queue jika ditemukan */
void moveFirst(Queue *Q, int value)
{
    LinkedListInt *prev = NULL;
    LinkedListInt *curr = Q->idx_head;

    while (curr != NULL && curr->infoint != value)
    {
        prev = curr;
        curr = curr->next;
    }

    if (prev != NULL)
    {
        prev->next = curr->next;
        if (curr == Q->idx_tail)
        {
            Q->idx_tail = prev;
        }
    }

    curr->next = Q->idx_head;
    Q->idx_head = curr;
}

/* ************ Destruktor ************ */

/* I.S. Queue mungkin kosong atau terisi */
/* F.S. Semua node dalam queue dibebaskan dari memori */
void freeQueue(Queue *q)
{
    freeLinkedListInt(q->idx_head);
    free(q->idx_head);
    free(q->idx_tail);
}