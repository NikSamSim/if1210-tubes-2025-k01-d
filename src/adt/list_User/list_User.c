#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/struct_Manager/struct_Manager.h"

void createDatabaseUser(DatabasePengguna *db_pengguna)
{
    db_pengguna->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

void addNewUser(DatabasePengguna *db_pengguna, Pengguna pengguna_baru)
{
    if (db_pengguna->jumlah >= db_pengguna->kapasitas)
    {
        db_pengguna->kapasitas *= 2;
        Pengguna *slot_baru = realloc(db_pengguna->pengguna, sizeof(Pengguna) * db_pengguna->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_pengguna->pengguna = slot_baru;
    }
    db_pengguna->pengguna[db_pengguna->jumlah++] = pengguna_baru;
}

int lastIdxUser(DatabasePengguna *db_pengguna)
{
    if (isDatabaseUserEmpty(db_pengguna))
    {
        return -1;
    }
    else
    {
        int max = db_pengguna->pengguna[0].id;
        for (int i = 1; i < db_pengguna->jumlah; i++)
        {
            if (max < db_pengguna->pengguna[i].id)
            {
                max = db_pengguna->pengguna[i].id;
            }
        }
        return max;
    }
}

boolean isDatabaseUserEmpty(DatabasePengguna *db_pengguna)
{
    return db_pengguna->jumlah == 0;
}

int searchUser(DatabasePengguna *db_pengguna, const char *username)
{
    for (int i = 0; i < db_pengguna->jumlah; i++)
    {
        if (strcmp(db_pengguna->pengguna[i].username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void swapUser(Pengguna *a, Pengguna *b)
{
    Pengguna temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void sortUser(Pengguna arr[], int n, int mode, int ascending)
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
                hasil = arr[j].id - arr[j + 1].id;
            }
            else
            {
                hasil = bandingkanNama(arr[j].username, arr[j + 1].username);
            }

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
            {
                swapUser(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void deleteUser(DatabasePengguna *db_pengguna, int idx)
{
    for (int i = idx; i < db_pengguna->jumlah; i++)
    {
        db_pengguna->pengguna[i] = db_pengguna->pengguna[i + 1];
    }
    db_pengguna->jumlah--;
}

void copyDatabasePengguna(const DatabasePengguna *asal, DatabasePengguna *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * tujuan->kapasitas);

    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->pengguna[i] = asal->pengguna[i];
    }
}

void freeDatabasePengguna(DatabasePengguna *db_pengguna)
{
    free(db_pengguna->pengguna);
    db_pengguna->pengguna = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}
