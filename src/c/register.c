#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boolean.h"
#include "adt.h"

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
        printf("Registrasi gagal! Pasien dengan nama Denis sudah terdaftar.");
    }
    else
    {
        Pengguna pengguna_baru;
        pengguna_baru.id = db->jumlah + 1;
        strcpy(pengguna_baru.username, username);
        strcpy(pengguna_baru.password, password);

        addNewUser(db, pengguna_baru);
        printf("Selamat datang, %s! Ada keluhan apa?\n", username);
    }
}