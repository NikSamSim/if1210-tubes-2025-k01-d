/* File     : linkedlist_int.h */
/* ADT LinkedListInt untuk menyimpan bilangan bulat (int) secara dinamis */
/* Representasi menggunakan pointer (linked list satu arah) */
/* Menyediakan operasi dasar seperti insert, delete, get, set, dan free */

#ifndef LINKEDLIST_INT_H
#define LINKEDLIST_INT_H

#include "boolean.h"

/* ********** Definisi ADT Linked List ********** */
typedef struct LinkedListInt
{
    int infoint;
    struct LinkedListInt *next;
} LinkedListInt;

/* ********** Konstruktor ********** */
void createLinkedListInt(LinkedListInt **L, int info);
/* I.S. sembarang */
/* F.S. Terbentuk node baru dengan info = info dan next = NULL */

/* ********** Predikat ********** */
boolean isLinkedListIntEmpty(LinkedListInt *L);
/* Mengembalikan true jika L kosong (NULL) */

/* ********** Operasi Search ********** */
int indexofLinkedListInt(LinkedListInt *L, int value);
/* Mengembalikan indeks pertama dari elemen bernilai value */
/* Jika tidak ditemukan, mengembalikan -1 */

/* ********** Operasi Akses ********** */
int lengthLinkedListInt(LinkedListInt *L);
/* Mengembalikan panjang linked list */

int getElementAtLinkedListInt(LinkedListInt *L, int idx);
/* Mengembalikan nilai elemen pada indeks idx */
/* Jika tidak ada elemen, mengembalikan 0 */

void setElementAtLinkedListInt(LinkedListInt *L, int idx, int value);
/* Mengubah nilai elemen pada indeks idx menjadi value */

/* ********** Operasi Insert ********** */
void insertFirstLinkedListInt(LinkedListInt **L, int value);
/* Menambahkan elemen di awal linked list */

void insertLastLinkedListInt(LinkedListInt **L, int value);
/* Menambahkan elemen di akhir linked list */

void insertAtLinkedListInt(LinkedListInt **L, int value, int idx);
/* Menambahkan elemen di indeks tertentu jika valid */
/* Jika idx = 0, sama seperti insertFirst */

/* ********** Operasi Delete ********** */
void deleteFirstLinkedListInt(LinkedListInt **L, int *value);
/* Menghapus elemen pertama dan mengembalikannya melalui *value */

void deleteLastLinkedListInt(LinkedListInt **L, int *value);
/* Menghapus elemen terakhir dan mengembalikannya melalui *value */

void deleteAtLinkedListInt(LinkedListInt **L, int idx, int *value);
/* Menghapus elemen pada indeks idx dan mengembalikannya melalui *value */

/* ********** Destruktor ********** */
void freeLinkedListInt(LinkedListInt *L);
/* I.S. L mungkin kosong atau terisi */
/* F.S. Semua node di L dibebaskan dari memori */

#endif