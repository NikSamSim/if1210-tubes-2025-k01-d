#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

/*====== KONSTRUKTOR =====*/
void createDatabaseDokter(DatabaseDokter *dd)
{
    dd->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    dd->jumlah = 0;
    dd->kapasitas = MAX_CAPACITY;
}

/*===== GETTER =====*/
int ruanganDokter(DatabaseDokter *dd, int i)
{
    return dd->dokter[i].ruang;
}

char *ruanganDokterStr(Denah *d, DatabaseDokter *dd, int i)
{
    static char ruanganStr[20];
    int ruang = ruanganDokter(dd, i);
    if (ruang == -1)
    {
        strcpy(ruanganStr, "-");
    }
    else
    {
        int row = ruang / d->kolom;
        int col = ruang % d->kolom;
        sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
    }
    return ruanganStr;
}

void addNewDokter(DatabaseDokter *dd, Pengguna p)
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

    Dokter dokter_baru;
    dokter_baru.data = malloc(sizeof(Pengguna));
    if (dokter_baru.data == NULL)
    {
        fprintf(stderr, "Gagal malloc untuk dokter_baru.data\n");
        exit(EXIT_FAILURE);
    }
    *(dokter_baru.data) = p;
    dokter_baru.ruang = -1;
    dokter_baru.aura = 0;

    dd->dokter[dd->jumlah++] = dokter_baru;
}

int searchDokterByUsername(DatabaseDokter *dd, const char *username)
{
    for (int i = 0; i < dd->jumlah; i++)
    {
        if (strcmp(dd->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

int searchDokterById(DatabaseDokter *db_dokter, int *id_dokter)
{
    for (int i = 0; i < db_dokter->jumlah; i++)
    {
        if (&db_dokter->dokter[i].data->id == id_dokter)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

int searchRuanganDokter(Denah *denah_rs, Pengguna *current_user)
{
    for (int r = 0; r < denah_rs->baris; r++)
    {
        for (int c = 0; c < denah_rs->kolom; c++)
        {
            if (denah_rs->grid[r][c].dokter != NULL &&
                denah_rs->grid[r][c].dokter->data->id == current_user->id)
            {
                return r + (c * denah_rs->baris);
            }
        }
    }
    return IDX_UNDEFF;
}

void freeDatabaseDokter(DatabaseDokter *dd)
{
    free(dd->dokter);
    dd->dokter = NULL;
    dd->jumlah = 0;
    dd->kapasitas = 0;
}