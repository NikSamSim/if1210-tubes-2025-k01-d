#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void createDatabaseDokter(DatabaseDokter *dd)
{
    dd->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    dd->jumlah = 0;
    dd->kapasitas = MAX_CAPACITY;
}

void addNewDokter(DatabaseDokter *dd, Dokter dokter_baru)
{
    if (dd->jumlah >= dd->kapasitas)
    {
        dd->kapasitas *= 2;
        Dokter *slot_baru = realloc(dd->dokter, sizeof(Dokter) * dd->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        dd->dokter = slot_baru;
    }
    dd->dokter[dd->jumlah++] = dokter_baru;
}

int searchDokter(DatabaseDokter *dd, const char *username)
{
    for (int i = 0; i < dd->jumlah; i++)
    {
        if (strcmp(dd->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void freeDatabaseDokter(DatabaseDokter *dd)
{
    free(dd->dokter);
    dd->dokter = NULL;
    dd->jumlah = 0;
    dd->kapasitas = 0;
}
