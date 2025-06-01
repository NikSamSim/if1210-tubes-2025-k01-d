/* File     : adt_Stack.h */
/* ADT Stack untuk menyimpan pointer ke Obat menggunakan array statik */
/* Implementasi dalam bahasa C menggunakan top-of-stack dan pointer */
/* Menyediakan operasi dasar seperti push, pop, copy, dan konversi ke/dari ListObat */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

#define IDX_TOP(s) (s).idx_top
#define DATA_TOP(s) (s).data[(s).idx_top]

/* ********** Konstruktor ********** */

/* I.S. sembarang */
/* F.S. Terbentuk stack kosong dengan idx_top = IDX_UNDEFF */
void createStack(Stack *s)
{
    IDX_TOP(*s) = IDX_UNDEFF;
}

/* ********** Predikat ********** */

/* Mengembalikan true jika stack kosong */
/* I.S. s sudah terinisialisasi
   F.S. mengembalikan true jika stack kosong (idx_top ==
        IDX_UNDEFF), false jika tidak kosong
*/
boolean isStackEmpty(Stack *s)
{
    return IDX_TOP(*s) == IDX_UNDEFF;
}

/* Mengembalikan true jika stack penuh (MAX_STACK) */
/* I.S. s sudah terinisialisasi
   F.S. mengembalikan true jika stack penuh (idx_top ==
        MAX_STACK - 1), false jika belum penuh
*/
boolean isStackFull(Stack *s)
{
    return IDX_TOP(*s) == MAX_STACK - 1;
}

/* Mengembalikan banyak elemen dalam stack */
/* I.S. s sudah terinisialisasi
   F.S. mengembalikan banyak elemen dalam stack (idx_top + 1)
*/
int lengthStack(Stack *s)
{
    return s->idx_top + 1;
}

/* ********** Operasi Add/Delete ********** */

/* Menambahkan Obat val ke atas stack */
/* Alokasi memori baru untuk setiap elemen */
/* I.S. s sudah terinisialisasi, mungkin kosong atau berisi
       elemen
   F.S. jika stack belum penuh, elemen val ditambahkan ke atas
        stack
*/
void push(Stack *s, Obat val)
{
    if (!isStackFull(s))
    {
        Obat *obat_baru = (Obat *)malloc(sizeof(Obat));
        if (obat_baru != NULL)
        {
            *obat_baru = val;
            s->idx_top++;
            s->data[s->idx_top] = obat_baru;
        }
    }
}

/* Menghapus elemen paling atas dari stack dan menyimpannya ke *obat */
/* I.S. s sudah terinisialisasi dan tidak kosong
   F.S. elemen paling atas stack dikeluarkan dan disalin ke obat,
        ukuran stack berkurang satu
*/
void pop(Stack *s, Obat *obat)
{
    if (!isStackEmpty(s))
    {
        obat->id = s->data[s->idx_top]->id;
        strcpy(obat->nama, s->data[s->idx_top]->nama);
        s->data[s->idx_top] = NULL;
        s->idx_top--;
    }
}

/* Mengembalikan elemen paling atas tanpa menghapusnya */
/* I.S. s sudah terinisialisasi
   F.S. mengembalikan elemen paling atas dari stack tanpa
        mengubah stack. Jika stack kosong, mengembalikan Obat
        kosong (id = 0, nama = ""
*/
Obat peek(Stack *s)
{
    Obat kosong = {0, ""};
    if (!isStackEmpty(s))
    {
        return *(s->data[s->idx_top]);
    }
    return kosong;
}

/* ********** Operasi Lain ********** */

/* Menyalin isi stack in ke out (shallow copy pointer) */
/* I.S. in sudah terinisialisasi dan berisi elemen stack
   F.S. out berisi salinan dari in, termasuk idx_top dan
        elemen-elemennya
*/
void copyStack(Stack in, Stack *out)
{
    if (!isStackEmpty(&in))
    {
        out->idx_top = in.idx_top;
        for (int i = 0; i <= in.idx_top; i++)
        {
            out->data[i] = in.data[i];
        }
    }
}

/* Membalik urutan elemen dalam stack */
void reverseStack(Stack *s)
{
    if (isStackEmpty(s))
        return;

    int n = s->idx_top + 1;

    for (int i = 0; i < n / 2; i++)
    {
        Obat *temp = s->data[i];
        s->data[i] = s->data[n - i - 1];
        s->data[n - i - 1] = temp;
    }
}

/* Mengisi stack dari ListObat l dengan urutan dari belakang list ke atas stack */
void listToStack(ListObat *l, Stack *s)
{
    // Menghasilkan stack dengan elemen paling atas adalah elemen terakhir list
    if (isStackEmpty(s))
    {
        for (int i = l->jumlah - 1; i >= 0; i--)
        {
            push(s, l->data[i]);
        }
    }
}

/* Mengubah isi stack menjadi ListObat dengan urutan dari bawah stack ke atas list */
void stacktoList(Stack *s, ListObat *l)
{
    Stack s_copy;
    createStack(&s_copy);
    copyStack(*s, &s_copy); // Salin stack agar tidak merusak stack asli

    Obat temp;
    Stack s_reversed;
    createStack(&s_reversed);

    // Balik dulu stack supaya obat di dasar jadi pertama di list
    while (!isStackEmpty(&s_copy))
    {
        pop(&s_copy, &temp);
        push(&s_reversed, temp);
    }

    // Masukkan ke list dari bawah stack (urutan minum pertama)
    while (!isStackEmpty(&s_reversed))
    {
        pop(&s_reversed, &temp);
        insertLastListObat(l, &temp);
    }
}

/* Membandingkan dua stack dan menghitung perbedaan urutan ID Obat */
/* Mengembalikan jumlah ketidaksesuaian ID antara dua stack */
int compareStack(Stack *s_perut, Stack *s_obat)
{
    int kesalahan = 0;

    Stack s_copy_perut;
    createStack(&s_copy_perut);
    copyStack(*s_perut, &s_copy_perut);

    Stack s_copy_obat;
    createStack(&s_copy_obat);
    copyStack(*s_obat, &s_copy_obat);

    while (!isStackEmpty(&s_copy_perut) && !isStackEmpty(&s_copy_obat))
    {
        Obat obat_diperut;
        pop(&s_copy_perut, &obat_diperut);
        Obat obat_dokter;
        pop(&s_copy_obat, &obat_dokter);

        if (obat_diperut.id != obat_dokter.id)
        {
            kesalahan++;
        }
    }

    return kesalahan;
}
/* ********** Destruktor ********** */

/* I.S. Stack mungkin kosong atau terisi */
/* F.S. Stack dikosongkan, idx_top = IDX_UNDEFF */
void freeStack(Stack *s)
{
    s->idx_top = IDX_UNDEFF;
}
