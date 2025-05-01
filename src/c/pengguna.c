#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void CreateDatabase(DatabasePengguna *db)
{
    db->data = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void AddNewUser(DatabasePengguna *db, Pengguna pengguna_baru)
{
    if (db->jumlah >= db->kapasitas)
    {
        db->kapasitas *= 2;
        db->data = realloc(db->data, sizeof(Pengguna) * db->kapasitas);
    }
    db->data[db->jumlah++] = pengguna_baru;
}

int SearchUser(DatabasePengguna *db, const char *username)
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