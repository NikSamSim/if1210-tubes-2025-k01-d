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
/* I.S. l belum dialokasikan. */
/* F.S. Mengalokasi array obat dengan kapasitas MAX_LIST,
       jumlah diinisialisasi 0, kapasitas diset MAX_LIST. */
void createListObat(ListObat *l)
{
    l->data = (Obat *)malloc(MAX_LIST * sizeof(Obat));
    l->jumlah = 0;
    l->kapasitas = MAX_LIST;
}

/* ************ Predikat ************ */

/* Mengirim true jika list obat kosong */
/* I.S. l terdefinisi.
  F.S. Menghasilkan TRUE jika list obat kosong (jumlah == 0),
       FALSE jika tidak.
*/
boolean isListObatEmpty(ListObat *l)
{
    return l->jumlah == 0;
}

/* I.S. l terdefinisi.
  F.S. Menghasilkan TRUE jika idx adalah indeks valid dalam
       list obat (0 <= idx < jumlah), FALSE jika tidak.
*/
boolean isIdxListObatValid(ListObat *l, int idx)
{
    return (idx >= 0 && idx < l->jumlah);
}

/* ************ Operasi Insert ************ */

/* I.S. l terdefinisi, mungkin penuh atau tidak.
  F.S. Menyisipkan val pada posisi pertama list obat,
       memperluas kapasitas jika perlu,
       dan menggeser elemen lain ke belakang.
 */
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
/* I.S. l terdefinisi, idx dalam rentang [0..jumlah].
   F.S. Menyisipkan val pada posisi idx di list obat,
       memperluas kapasitas jika perlu,
       dan menggeser elemen setelah idx ke kanan.
       Jika idx tidak valid, tidak ada perubahan.
 */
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
/* I.S. l terdefinisi, mungkin penuh atau tidak.
   F.S. Menambahkan val di akhir list obat,
       memperluas kapasitas jika perlu.
 */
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
/* I.S. l terdefinisi, idx valid (0 <= idx < jumlah).
   F.S. Menghapus elemen pada indeks idx dari list obat,
       menyimpan nilainya ke val,
       dan menggeser elemen setelahnya ke kiri.
       Jika idx tidak valid, tidak ada perubahan.
 */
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
/* I.S. lo terdefinisi.
   F.S. Menampilkan seluruh nama obat dalam list ke layar,
       dalam format bernomor urut mulai dari 1.
*/
void printListObat(ListObat *lo)
{
    for (int i = 0; i < lo->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, lo->data[i].nama);
    }
}

/* ************ Destruktor ************ */

/* Dealokasi memori yang digunakan list */
/* I.S. l terdefinisi dan dialokasikan.
   F.S. Menghapus alokasi memori list obat,
       mengosongkan data, dan menyetel jumlah serta kapasitas
       ke 0.
*/
void freeListObat(ListObat *l)
{
    free(l->data);
    l->data = NULL;
    l->jumlah = 0;
    l->kapasitas = 0;
}