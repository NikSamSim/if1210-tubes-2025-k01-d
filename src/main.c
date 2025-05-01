// Include any necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/Boolean.h"

int main()
{
    DatabasePengguna db;
    DatabasePasien dp;

    CreateDatabase(&db);
    CreateDatabasePasien(&dp);
    LoadUsers("users.csv", &db, &dp);

    printf("Data Pengguna:\n");
    for (int i = 0; i < db.jumlah; ++i)
    {
        printf("ID: %d, Username: %s, Nama: %s, Email: %s\n",
               db.data[i].id,
               db.data[i].username,
               db.data[i].nama,
               db.data[i].email);
    }

    int pilihan;
    scanf("%d", &pilihan);

    printf("Data pengguna berhasil dimuat.\n");
    int status_login = 0;
    Login(&db, &status_login);
}