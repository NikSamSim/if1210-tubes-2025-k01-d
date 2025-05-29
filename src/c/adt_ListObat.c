#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createListObat(ListObat *l)
{
    l->data = (Obat *)malloc(MAX_LIST * sizeof(Obat));
    l->jumlah = 0;
    l->kapasitas = MAX_LIST;
}

boolean isListObatEmpty(ListObat *l)
{
    return l->jumlah == 0;
}

boolean isIdxListObatValid(ListObat *l, int idx)
{
    return (idx >= 0 && idx < l->jumlah);
}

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

void insertLastListObat(ListObat *l, Obat *val)
{
    if (l->jumlah == l->kapasitas)
    {
        l->kapasitas *= 2;
        l->data = (Obat *)realloc(l->data, l->kapasitas * sizeof(Obat));
    }
    l->data[l->jumlah++] = *val;
}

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

void printListObat(ListObat *lo)
{
    for (int i = 0; i < lo->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, lo->data[i].nama);
    }
}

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

void freeListObat(ListObat *l)
{
    free(l->data);
    l->data = NULL;
    l->jumlah = 0;
    l->kapasitas = 0;
}