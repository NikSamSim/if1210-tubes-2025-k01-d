/* File : list_inventory.h */
/* Header untuk ADT ListInventory yang berisi daftar Obat dinamis */
/* ListInventory diimplementasi menggunakan alokasi dinamis dan resize otomatis */

#ifndef LIST_INVENTORY_H
#define LIST_INVENTORY_H

#define MAX_LIST 100

#include "boolean.h"
#include "list_Obat.h"

/* Definisi tipe ListObat (alias ListInventory) */
typedef struct
{
    Obat *data;    /* Array dinamis yang menyimpan elemen Obat */
    int jumlah;    /* Jumlah elemen yang terisi */
    int kapasitas; /* Kapasitas maksimal array data saat ini */
} ListObat;

/* ************ Konstruktor/Kreator ************ */
/* Membuat list obat kosong dengan kapasitas awal MAX_LIST */
/* I.S. sembarang */
/* F.S. list obat kosong terinisialisasi */
void createListObat(ListObat *l);

/* ************ Predikat ************ */
/* Mengirim true jika list obat kosong */
boolean isListObatEmpty(ListObat *l);

/* Mengirim true jika indeks idx valid untuk list obat */
/* Indeks valid jika 0 <= idx < jumlah */
boolean isIdxListObatValid(ListObat *l, int idx);

/* ************ Manipulasi list ************ */
/* Membalik urutan elemen list obat */
void reverseListObat(ListObat *l);

/* Menyisipkan elemen val di awal list */
void insertFirstListObat(ListObat *l, Obat val);

/* Menyisipkan elemen val di indeks idx */
/* Jika indeks tidak valid, operasi tidak dilakukan */
void insertAtListObat(ListObat *l, Obat *val, int idx);

/* Menambahkan elemen val di akhir list */
void insertLastListObat(ListObat *l, Obat *val);

/* Menghapus elemen di indeks idx dan menyimpan hasilnya di val */
/* Jika indeks tidak valid, operasi tidak dilakukan */
void deleteAtListObat(ListObat *l, Obat *val, int idx);

/* ************ Operasi lain ************ */
/* Mencetak list obat ke layar */
void printListObat(ListObat *lo);

/* Menyalin isi list l_in ke list l_out */
/* l_out harus sudah diinisialisasi */
void copyListObat(ListObat l_in, ListObat *l_out);

/* Dealokasi memori yang digunakan list */
void freeListObat(ListObat *l);

#endif