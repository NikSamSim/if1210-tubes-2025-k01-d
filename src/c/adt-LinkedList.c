<<<<<<<< HEAD:src/adt/linkedlist_Int.c
========
/* File     : adt_LinkedList.c */
/* ADT LinkedListInt untuk menyimpan bilangan bulat (int) secara dinamis */
/* Representasi menggunakan pointer (linked list satu arah) */
/* Menyediakan operasi dasar seperti insert, delete, get, set, dan free */

#include <stdio.h>
>>>>>>>> origin/main:src/c/adt-LinkedList.c
#include <stdlib.h>
#include "linkedlist_Int.h"

/* ********** Konstruktor ********** */

/* I.S. sembarang */
/* F.S. Terbentuk node baru dengan info = info dan next = NULL */
void createLinkedListInt(LinkedListInt **L, int info)
{
    *L = (LinkedListInt *)malloc(sizeof(LinkedListInt));
    (*L)->infoint = info;
    (*L)->next = NULL;
}

/* ********** Predikat ********** */

/* Mengembalikan true jika L kosong (NULL) */
/* I.S. Parameter L terdefinisi (bisa NULL atau bukan).
   F.S. Menghasilkan TRUE jika linked list kosong (L == NULL), FALSE jika tidak kosong.
*/
boolean isLinkedListIntEmpty(LinkedListInt *L)
{
    return L == NULL;
}

/* ********** Operasi Search ********** */

/* Mengembalikan indeks pertama dari elemen bernilai value */
/* I.S. L terdefinisi (bisa NULL).
   F.S. Menghasilkan indeks pertama dari node yang memiliki
       infoint = value, atau -1 jika tidak ditemukan.
 */
int indexofLinkedListInt(LinkedListInt *L, int value)
{
    int idx = 0;
    while (L != NULL && L->infoint != value)
    {
        L = L->next;
        idx++;
    }
    if (L != NULL)
    {
        return idx;
    }
    else
    {
        return IDX_UNDEFF;
    }
}

/* ********** Operasi Akses ********** */

/* Mengembalikan panjang linked list */
/* I.S. L terdefinisi (bisa NULL).
   F.S. Menghasilkan panjang (jumlah node) linked list.
*/
int lengthLinkedListInt(LinkedListInt *L)
{
    int length = 0;
    while (L != NULL)
    {
        L = L->next;
        length++;
    }
    return length;
}

/* Mengembalikan nilai elemen pada indeks idx */
/* Jika tidak ada elemen, mengembalikan 0 */
/* I.S. L terdefinisi (bisa NULL), idx >= 0.
   F.S. Menghasilkan nilai infoint pada indeks ke-idx dalam
        linked list, atau 0 jika indeks di luar jangkauan.
*/
int getElementAtLinkedListInt(LinkedListInt *L, int idx)
{
    while (L != NULL && idx--)
    {
        L = L->next;
    }
    if (L == NULL)
    {
        return 0;
    }
    else
    {
        return L->infoint;
    }
}

/* Mengubah nilai elemen pada indeks idx menjadi value */
void setElementAtLinkedListInt(LinkedListInt *L, int idx, int value)
{
    while (L != NULL && idx--)
    {
        L = L->next;
    }
    if (L != NULL)
    {
        L->infoint = value;
    }
}

/* ********** Operasi Insert ********** */

/* Menambahkan elemen di awal linked list */
/* I.S. L terdefinisi (bisa NULL), idx >= 0.
   F.S. Jika indeks idx valid, nilai infoint pada node ke-idx
        diubah menjadi value. Jika idx tidak valid (di luar
        jangkauan), tidak ada perubahan.
*/
void insertFirstLinkedListInt(LinkedListInt **L, int value)
{
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    newNode->next = *L;
    *L = newNode;
}

/* Menambahkan elemen di akhir linked list */
/* I.S. L terdefinisi (bisa NULL).
   F.S. Menambahkan node baru dengan nilai infoint = value di
        akhir linked list L.
*/
void insertLastLinkedListInt(LinkedListInt **L, int value)
{
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    if (isLinkedListIntEmpty(*L))
    {
        *L = newNode;
    }
    else
    {
        LinkedListInt *temp = *L;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

/* Menambahkan elemen di indeks tertentu jika valid */
/* I.S. L terdefinisi (bisa NULL), idx >= 0.
   F.S. Menyisipkan node baru dengan infoint = value pada
        posisi idx di linked list L. Jika idx = 0, node baru
        ditambahkan di awal. Jika idx > panjang list, tidak ada
        perubahan.

*/
void insertAtLinkedListInt(LinkedListInt **L, int value, int idx)
{
    if (idx == 0)
    {
        insertFirstLinkedListInt(L, value);
    }
    else
    {
        LinkedListInt *newNode;
        createLinkedListInt(&newNode, value);
        LinkedListInt *temp = *L;
        for (int i = 0; i < idx - 1 && temp != NULL; i++)
        {
            temp = temp->next;
        }
        if (temp != NULL)
        {
            newNode->next = temp->next;
            temp->next = newNode;
        }
    }
}

/* ********** Operasi Delete ********** */

/* Menghapus elemen pertama dan mengembalikannya melalui *value */
/* I.S. L terdefinisi dan tidak kosong.
   F.S. Node pertama dihapus, nilai infoint-nya disimpan ke
        value, dan L menunjuk ke node berikutnya.
*/
void deleteFirstLinkedListInt(LinkedListInt **L, int *value)
{
    if (!isLinkedListIntEmpty(*L))
    {
        LinkedListInt *temp = *L;
        *value = temp->infoint;
        *L = (*L)->next;
        free(temp);
    }
}

/* Menghapus elemen terakhir dan mengembalikannya melalui *value */
/* I.S. L terdefinisi dan tidak kosong.
   F.S. Node terakhir dihapus, nilai infoint-nya disimpan ke
        value, dan node sebelumnya menjadi ujung baru linked
        list.
*/
void deleteLastLinkedListInt(LinkedListInt **L, int *value)
{
    if (!isLinkedListIntEmpty(*L))
    {
        LinkedListInt *temp = *L;
        if (temp->next == NULL)
        {
            *value = temp->infoint;
            free(temp);
            *L = NULL;
        }
        else
        {
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            *value = temp->infoint;
            free(temp->next);
            temp->next = NULL;
        }
    }
}

/* Menghapus elemen pada indeks idx dan mengembalikannya melalui *value */
/* I.S. L terdefinisi (bisa NULL), idx >= 0.
   F.S. Menghapus node pada posisi idx di linked list L jika
        ada, nilai infoint node yang dihapus disimpan ke value.
        Jika idx di luar jangkauan atau list kosong, tidak ada
        perubahan.
*/
void deleteAtLinkedListInt(LinkedListInt **L, int idx, int *value)
{
    if (L == NULL || *L == NULL)
    {
        // Linked list kosong, tidak bisa hapus
        return;
    }

    if (idx == 0)
    {
        deleteFirstLinkedListInt(L, value);
    }
    else
    {
        LinkedListInt *temp = *L;
        // Cari node sebelum idx
        for (int i = 0; i < idx - 1 && temp != NULL; i++)
        {
            temp = temp->next;
        }

        if (temp == NULL || temp->next == NULL)
        {
            // Index out of bound
            return;
        }

        LinkedListInt *toDelete = temp->next;
        if (value != NULL)
        {
            *value = toDelete->infoint;
        }
        temp->next = toDelete->next;
        free(toDelete);
    }
}

/* ********** Destruktor ********** */

/* I.S. L mungkin kosong atau terisi */
/* F.S. Semua node di L dibebaskan dari memori */
void freeLinkedListInt(LinkedListInt *L)
{
    LinkedListInt *temp;
    while (L != NULL)
    {
        temp = L;
        L = L->next;
        free(temp);
    }
}