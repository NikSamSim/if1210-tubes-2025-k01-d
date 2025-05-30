#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <list_Dokter.h>

/*====== KONSTRUKTOR =====*/
void createDatabaseDokter(DatabaseDokter *db_dokter)
{
    db_dokter->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    db_dokter->jumlah = 0;
    db_dokter->kapasitas = MAX_CAPACITY;
}

/*===== GETTER =====*/
int ruanganDokter(DatabaseDokter *db_dokter, int i)
{
    return db_dokter->dokter[i].ruang;
}

char *ruanganDokterStr(Denah *d, DatabaseDokter *db_dokter, int i)
{
    static char ruanganStr[20];
    int ruang = ruanganDokter(db_dokter, i);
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

void addNewDokter(DatabaseDokter *db_dokter, Pengguna p)
{
    if (db_dokter->jumlah >= db_dokter->kapasitas)
    {
        db_dokter->kapasitas *= 2;
        Dokter *slot_baru = realloc(db_dokter->dokter, sizeof(Dokter) * db_dokter->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_dokter->dokter = slot_baru;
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

    db_dokter->dokter[db_dokter->jumlah++] = dokter_baru;
}

int searchDokterByUsername(DatabaseDokter *db_dokter, const char *username)
{
    for (int i = 0; i < db_dokter->jumlah; i++)
    {
        if (strcmp(db_dokter->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

int searchDokterById(DatabaseDokter *db_pengguna_dokter, int id_dokter)
{
    for (int i = 0; i < db_pengguna_dokter->jumlah; i++)
    {
        if (db_pengguna_dokter->dokter[i].data->id == id_dokter)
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

void swapDokter(Dokter *a, Dokter *b)
{
    Dokter temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void sortDokter(Dokter arr[], int n, int mode, int ascending)
{
    int i;
    int j;
    int hasil;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (mode == 1)
            {
                hasil = arr[j].data->id - arr[j + 1].data->id;
            }
            else
            {
                hasil = bandingkanNama(arr[j].data->username, arr[j + 1].data->username);
            }

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
            {
                swapDokter(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void copyDatabaseDokter(const DatabaseDokter *asal, DatabaseDokter *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->dokter = (Dokter *)malloc(sizeof(Dokter) * tujuan->kapasitas);
    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->dokter[i] = asal->dokter[i];
    }
}

void freeDatabaseDokter(DatabaseDokter *db_dokter)
{
    free(db_dokter->dokter);
    db_dokter->dokter = NULL;
    db_dokter->jumlah = 0;
    db_dokter->kapasitas = 0;
}