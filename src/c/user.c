#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void CreateDatabase(databasePengguna *db)
{
    db->data = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void AddNewUser(databasePengguna *db, Pengguna pengguna_baru)
{
    if (db->jumlah >= db->kapasitas)
    {
        db->kapasitas *= 2;
        Pengguna *new_data = realloc(db->data, sizeof(Pengguna) * db->kapasitas);
        if (new_data == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db->data = new_data;
    }
    db->data[db->jumlah++] = pengguna_baru;
}

int SearchUser(databasePengguna *db, const char *username)
{
    for (int i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->data[i].username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void FreeDatabase(databasePengguna *db)
{
    free(db->data);
    db->data = NULL;
    db->jumlah = 0;
    db->kapasitas = 0;
}
