/* File     : stack.h */
/* ADT Stack untuk menyimpan pointer ke Obat menggunakan array statik */
/* Implementasi dalam bahasa C menggunakan top-of-stack dan pointer */
/* Menyediakan operasi dasar seperti push, pop, copy, dan konversi ke/dari ListObat */

#ifndef STACK_H
#define STACK_H

#include "boolean.h"
#include "list_Obat.h"
#include "list_Inventory.h"

#define MAX_STACK 100
#define IDX_UNDEFF -1
#define IDX_TOP(s) (s).idx_top
#define DATA_TOP(s) (s).data[(s).idx_top]

/* ********** Definisi ADT Stack ********** */
typedef struct
{
    Obat *data[MAX_STACK];
    int idx_top;
} Stack;

/* ********** Konstruktor / Destruktor ********** */
void createStack(Stack *s);
/* I.S. sembarang */
/* F.S. Terbentuk stack kosong dengan idx_top = IDX_UNDEFF */

void freeStack(Stack *s);
/* I.S. Stack mungkin kosong atau terisi */
/* F.S. Stack dikosongkan, idx_top = IDX_UNDEFF */

/* ********** Operasi Predikat ********** */
boolean isStackEmpty(Stack *s);
/* Mengembalikan true jika stack kosong */

boolean isStackFull(Stack *s);
/* Mengembalikan true jika stack penuh (MAX_STACK) */

int lengthStack(Stack *s);
/* Mengembalikan banyak elemen dalam stack */

/* ********** Operasi Dasar ********** */
void push(Stack *s, Obat val);
/* Menambahkan Obat val ke atas stack */
/* Alokasi memori baru untuk setiap elemen */

void pop(Stack *s, Obat *o);
/* Menghapus elemen paling atas dari stack dan menyimpannya ke *o */

Obat peek(Stack *s);
/* Mengembalikan elemen paling atas tanpa menghapusnya */
/* Jika kosong, mengembalikan Obat dengan id = 0 dan nama = "" */

/* ********** Operasi Lain ********** */
void copyStack(Stack in, Stack *out);
/* Menyalin isi stack in ke out (shallow copy pointer) */

void reverseStack(Stack *s);
/* Membalik urutan elemen dalam stack */

void listToStack(ListObat *l, Stack *s);
/* Mengisi stack dari ListObat l dengan urutan dari belakang list ke atas stack */

void stacktoList(Stack *s, ListObat *l);
/* Mengubah isi stack menjadi ListObat dengan urutan dari bawah stack ke atas list */

void printStack(Stack *s);
/* Mencetak isi stack dari atas ke bawah ke layar */

int compareStack(Stack *s_perut, Stack *s_obat);
/* Membandingkan dua stack dan menghitung perbedaan urutan ID Obat */
/* Mengembalikan jumlah ketidaksesuaian ID antara dua stack */

#endif