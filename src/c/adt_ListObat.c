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

void insertFirstListObat(ListObat *l, Obat *val)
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

    l->data[0] = *val;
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

void freeListObat(ListObat *l)
{
    free(l->data);
    l->data = NULL;
    l->jumlah = 0;
    l->kapasitas = 0;
}
