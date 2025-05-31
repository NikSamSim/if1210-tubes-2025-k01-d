/* File : adt_ListObat.h */
/* Header untuk ADT ListInventory yang berisi daftar Obat dinamis */
/* ListInventory diimplementasi menggunakan alokasi dinamis dan resize otomatis */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* Membuat list obat kosong dengan kapasitas awal MAX_LIST */
/* I.S. sembarang */
/* F.S. list obat kosong terinisialisasi */
void createListObat(ListObat *l)
{
    l->data = (Obat *)malloc(MAX_LIST * sizeof(Obat));
    l->jumlah = 0;
    l->kapasitas = MAX_LIST;
}

/* ************ Predikat ************ */

/* Mengirim true jika list obat kosong */
boolean isListObatEmpty(ListObat *l)
{
    return l->jumlah == 0;
}

/* Mengirim true jika indeks idx valid untuk list obat */
/* Indeks valid jika 0 <= idx < jumlah */
boolean isIdxListObatValid(ListObat *l, int idx)
{
    return (idx >= 0 && idx < l->jumlah);
}

/* ************ Operasi Insert ************ */

/* Menyisipkan elemen val di awal list */
void insertFirstListObat(ListObat *l, Obat val)
{
    if (l->jumlah == l->kapasitas)
    {
        l->kapasitas *= 2;
        l->data = (Obat *)realloc(l->data, l->kapasitas * sizeof(Obat));
    }

    for (int i = l->jumlah; i > 0; i--)
    {
        l->data[i] = l->data[i - 1];
    }

    l->data[0] = val;
    l->jumlah++;
}

/* Menyisipkan elemen val di indeks idx */
/* Jika indeks tidak valid, operasi tidak dilakukan */
void insertAtListObat(ListObat *l, Obat *val, int idx)
{
    if (idx < 0 || idx > l->jumlah)
    {
        printf("Indeks tidak valid untuk penyisipan.\n");
        return;
    }

    if (l->jumlah == l->kapasitas)
    {
        l->kapasitas *= 2;
        l->data = (Obat *)realloc(l->data, l->kapasitas * sizeof(Obat));
    }

    for (int i = l->jumlah; i > idx; i--)
    {
        l->data[i] = l->data[i - 1];
    }

    l->data[idx] = *val;
    l->jumlah++;
}

/* Menambahkan elemen val di akhir list */
void insertLastListObat(ListObat *l, Obat *val)
{
    if (l->jumlah == l->kapasitas)
    {
        l->kapasitas *= 2;
        l->data = (Obat *)realloc(l->data, l->kapasitas * sizeof(Obat));
    }
    l->data[l->jumlah++] = *val;
}

/* Menghapus elemen di indeks idx dan menyimpan hasilnya di val */
/* Jika indeks tidak valid, operasi tidak dilakukan */
void deleteAtListObat(ListObat *l, Obat *val, int idx)
{
    if (isIdxListObatValid(l, idx))
    {
        *val = l->data[idx];
        for (int i = idx; i < l->jumlah - 1; i++)
        {
            l->data[i] = l->data[i + 1];
        }
        l->jumlah--;
    }
}

/* ************ Operasi lain ************ */

/* Mencetak list obat ke layar */
void printListObat(ListObat *lo)
{
    for (int i = 0; i < lo->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, lo->data[i].nama);
    }
}

/* Menyalin isi list l_in ke list l_out */
/* l_out harus sudah diinisialisasi */
void copyListObat(ListObat l_in, ListObat *l_out)
{
    l_out->kapasitas = l_in.kapasitas;
    l_out->jumlah = l_in.jumlah;

    l_out->data = (Obat *)malloc(l_out->kapasitas * sizeof(Obat));

    for (int i = 0; i < l_in.jumlah; i++)
    {
        l_out->data[i] = l_in.data[i];
    }
}

/* Membalik urutan elemen list obat */
void reverseListObat(ListObat *l)
{
    int n = l->jumlah;
    for (int i = 0; i < n / 2; i++)
    {
        // Tukar elemen ke-i dengan elemen ke-(n - i - 1)
        Obat temp = l->data[i];
        l->data[i] = l->data[n - i - 1];
        l->data[n - i - 1] = temp;
    }
}

/* ************ Destruktor ************ */

/* Dealokasi memori yang digunakan list */
void freeListObat(ListObat *l)
{
    free(l->data);
    l->data = NULL;
    l->jumlah = 0;
    l->kapasitas = 0;
}