#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boolean.h"
#include "adt.h"

void Login(DatabasePengguna *db)
{
    printf(">>> Login\n");

    char username[50], password[50];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    int found = SearchUser(&db, username);
    if (found == -1)
    {
        printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
    }
    else
    {
        if (db->data[found].role == "Pasien")
        {
            printf("Selamat datang Manager %s!\n", username);
        }
        else if (db->data[found].role == "Manager")
        {
            printf("Selamat datang Dokter %s!\n", username);
        }
        else if (db->data[found].role == "Pasien")
        {
            printf("Selamat datang, %s! Ada keluhan apa?\n", username);
        }
    }
}
