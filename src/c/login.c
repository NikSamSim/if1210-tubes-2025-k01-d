#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boolean.h"
#include "adt.h"
#include "function.h"

void Login(DatabasePengguna *db, int *status_login)
{
    if (*status_login == 0)
    {
        printf(">>> Login\n");

        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = SearchUser(db, username);
        if (found == -1)
        {
            printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
        }
        else if (db->data[found].password == password)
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
            *status_login = 1;
        }
        else
        {
            printf("Password salah untuk pengguna bernama %s!\n", username);
        }
    }
    else
    {
        printf("Anda sudah login, silakan logout terlebih dahulu!\n");
    }
}
