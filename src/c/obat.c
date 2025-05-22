#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createDatabaseObat(DatabaseObat *db)
{
    db->data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void addNewObatToDatabase(DatabaseObat *db, Obat o)
{
    if (db->jumlah == db->kapasitas)
    {
        int kapasitasBaru = db->kapasitas * 2;
        Obat *temp = (Obat *)realloc(db->data, sizeof(Obat) * kapasitasBaru);
        db->data = temp;
        db->kapasitas = kapasitasBaru;
    }
    db->data[db->jumlah++] = o;
}

Obat *searchObat(ListObat *lo, int id)
{
    for (int i = 0; i < lo->jumlah; i++)
    {
        if (lo->data[i].id == id)
        {
            return &lo->data[i];
        }
    }
    return NULL;
}

void freeDatabaseObat(DatabaseObat *db)
{
    if (db->data != NULL)
    {
        free(db->data);
        db->data = NULL;
    }
    db->jumlah = 0;
    db->kapasitas = 0;
}

void createListObat(ListObat *lo)
{
    lo->jumlah = 0;
}

void insertUrutanObat(ListObat *list, Obat obat, int urutan_minum)
{
    if (list->jumlah >= MAX_LIST)
    {
        printf("List Obat penuh!\n");
        return;
    }

    int index = urutan_minum - 1;
    list->data[index] = obat;
    list->jumlah++;
}

void freeListObat(ListObat *lo)
{
    free(lo->data);
    lo->jumlah = 0;
}
