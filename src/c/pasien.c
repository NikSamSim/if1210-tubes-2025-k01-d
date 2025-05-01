#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void CreateDatabasePasien(DatabasePasien *dp)
{
    dp->data = malloc(sizeof(Pasien) * MAX_CAPACITY);
    dp->jumlah = 0;
    dp->kapasitas = MAX_CAPACITY;
}

void AddNewPasien(DatabasePasien *dp, Pasien pasien_baru)
{
    if (dp->jumlah >= dp->kapasitas)
    {
        dp->kapasitas *= 2;
        dp->data = realloc(dp->data, sizeof(Pasien) * dp->kapasitas);
    }

    dp->data[dp->jumlah++] = pasien_baru;
}

int SearchPasien(DatabasePasien *dp, const char *username)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (strcmp(dp->data[i].p->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}