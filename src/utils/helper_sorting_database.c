#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

void sortingDatabasePengguna(DatabasePengguna *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->pengguna[j].id > db_pengguna->pengguna[j + 1].id)
            {
                Pengguna temp = db_pengguna->pengguna[j];
                db_pengguna->pengguna[j] = db_pengguna->pengguna[j + 1];
                db_pengguna->pengguna[j + 1] = temp;
            }
        }
    }
}

void sortingDatabaseDokter(DatabaseDokter *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->dokter[j].data->id > db_pengguna->dokter[j + 1].data->id)
            {
                Dokter temp = db_pengguna->dokter[j];
                db_pengguna->dokter[j] = db_pengguna->dokter[j + 1];
                db_pengguna->dokter[j + 1] = temp;
            }
        }
    }
}

void sortingDatabasePasien(DatabasePasien *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->pasien[j].data->id > db_pengguna->pasien[j + 1].data->id)
            {
                Pasien temp = db_pengguna->pasien[j];
                db_pengguna->pasien[j] = db_pengguna->pasien[j + 1];
                db_pengguna->pasien[j + 1] = temp;
            }
        }
    }
}