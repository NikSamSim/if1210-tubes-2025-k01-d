/* File     : adt_LinkedList.c */
/* ADT LinkedListInt untuk menyimpan bilangan bulat (int) secara dinamis */
/* Representasi menggunakan pointer (linked list satu arah) */
/* Menyediakan operasi dasar seperti insert, delete, get, set, dan free */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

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
boolean isLinkedListIntEmpty(LinkedListInt *L)
{
    return L == NULL;
}

/* ********** Operasi Search ********** */
/* Mengembalikan indeks pertama dari elemen bernilai value */
/* Jika tidak ditemukan, mengembalikan -1 */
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
void insertFirstLinkedListInt(LinkedListInt **L, int value)
{
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    newNode->next = *L;
    *L = newNode;
}

/* Menambahkan elemen di akhir linked list */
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
/* Jika idx = 0, sama seperti insertFirst */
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