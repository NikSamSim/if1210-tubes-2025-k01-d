#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boolean.h"
#include "adt.h"
#include "function.h"

void Register(databasePengguna *db)
{
    printf(">>> Register\n");
    char username[50], password[50];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    if (SearchUser(db, username) != -1)
    {
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
    }
    else
    {
        Pengguna pengguna_baru;
        pengguna_baru.id = db->jumlah + 1;
        strcpy(pengguna_baru.username, username);
        strcpy(pengguna_baru.password, password);
        strcpy(pengguna_baru.role, "pasien");

        AddNewUser(db, pengguna_baru);
        printf("Selamat datang, %s! Ada keluhan apa?\n", username);
    }
}