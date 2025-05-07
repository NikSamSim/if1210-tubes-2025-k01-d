#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void loginPengguna(DatabasePengguna *db, boolean *status_login, Pengguna *current_user)
{
    if (*status_login == FALSE)
    {
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = searchUser(db, username);
        if (found == -1)
        {
            printf("Tidak ada Manager, Dokter, atau pun Pasien yang bernama %s\n", username);
        }
        else
        {
            if (strcmp(db->pengguna[found].password, password) == 0)
            {
                *(current_user) = db->pengguna[found];
                *status_login = TRUE;
                if (strcmp(db->pengguna[found].role, "manager") == 0)
                {
                    printf("Selamat datang Manager %s!\n", username);
                }
                else if (strcmp(db->pengguna[found].role, "dokter") == 0)
                {
                    printf("Selamat datang Dokter %s!\n", username);
                }
                else
                {
                    printf("Selamat datang, %s! Ada keluhan apa?\n", username);
                }
            }
            else
            {
                printf("Password salah untuk pengguna bernama %s!\n", username);
            }
        }
    }
    else
    {
        printf("Anda sudah login, silakan logout terlebih dahulu!\n");
    }
}

void registerPasien(DatabasePengguna *db, boolean *status_login)
{
    if(*status_login == FALSE){
        char username[50], password[50];
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        int found = caseInsensitiveChecker(&db, username);
        if (found != -1)
        {
            printf("Registrasi gagal! Pasien dengan nama %s sudah   terdaftar.\n", username);
        }
        else
        {
            Pengguna pengguna_baru;
            pengguna_baru.id = db->jumlah + 1;
            strcpy(pengguna_baru.username, username);
            strcpy(pengguna_baru.password, password);
            strcpy(pengguna_baru.role, "pasien");

            addNewUser(db, pengguna_baru);
            printf("Pasien %s berhasil ditambahkan!\n", username);
        }
    }else{
        printf("Anda sudah Login! Silahkan logout terlebih dahulu untuk registrasi") ;
    }
    
}