/* File     : queue_Pasien.h */
/* ADT Queue untuk menyimpan antrean ID pasien dalam bentuk linked list dinamis */
/* Implementasi dalam bahasa C menggunakan pointer dan linked list integer */
/* Menyediakan operasi dasar seperti enqueue, dequeue, copy, dan manipulasi posisi */

#ifndef QUEUE_PASIEN_H
#define QUEUE_PASIEN_H

#define IDX_UNDEFF -1

#include "boolean.h"
#include "linkedlist_Int.h"

/* ********** Definisi ADT Queue ********** */
typedef struct
{
    LinkedListInt *idxHead;
    LinkedListInt *idxTail;
    int size;
} Queue;

/* ************ Konstruktor / Destruktor ************ */
void createQueue(Queue *q);
/* I.S. sembarang */
/* F.S. Terbentuk queue kosong, idxHead dan idxTail bernilai NULL, size = 0 */

/* ************ Operasi Dasar Queue ************ */
int headQueue(Queue *q);
/* Mengembalikan nilai elemen paling depan dari queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */

int tailQueue(Queue *q);
/* Mengembalikan nilai elemen paling belakang dari queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */

boolean isQueueEmpty(Queue *q);
/* Mengembalikan true jika queue kosong */

int sizeQueue(Queue *q);
/* Mengembalikan jumlah elemen dalam queue */

/* ************ Operasi Tambah/Hapus ************ */
void enqueue(Queue *q, int value);
/* Menambahkan elemen bernilai value ke bagian belakang queue */

int dequeue(Queue *q);
/* Menghapus dan mengembalikan elemen di bagian depan queue */
/* Jika queue kosong, mengembalikan IDX_UNDEFF */

/* ************ Operasi Lain ************ */
int indexofQueue(Queue *q, int value);
/* Mengembalikan indeks (0-based) dari value dalam queue */
/* Jika tidak ditemukan, mengembalikan IDX_UNDEFF */

void copyQueue(Queue qIn, Queue *qOut);
/* Menyalin isi queue qIn ke qOut (deep copy) */

void moveFirst(Queue *Q, int value);
/* Memindahkan elemen dengan nilai value ke posisi pertama dalam queue jika ditemukan */

/* ************ Destruktor ************ */
void freeQueue(Queue *q);
/* I.S. Queue mungkin kosong atau terisi */
/* F.S. Semua node dalam queue dibebaskan dari memori */

#endif