#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/boolean.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("\nTidak ada nama folder yang diberikan!\n");
        printf("Usage : ./main <<nama_folder>>\n");
        return 1;
    }

    char *nama_folder_buka = argv[1];
    DatabasePengguna db;
    DatabasePasien dp;
    DatabaseDokter dd;
    Manager manager;
    Pengguna current_user;
    Denah d;
    boolean status_login = FALSE;

    // Inisialisasi Pengguna Aktif
    current_user.id = 0;
    strcpy(current_user.username, "");
    strcpy(current_user.password, "");
    strcpy(current_user.role, "");
    strcpy(current_user.riwayat_penyakit, "");

    createDatabaseUser(&db);
    createDatabasePasien(&dp);
    createDatabaseDokter(&dd);

    loadUser(nama_folder_buka, &db, &dp, &dd, &manager);
    muatDenahDariConfig("file/config.txt", &d, &dd, &db);

    welcomePage();
    perintahPage();

    char perintah[20];
    printf(">>> ");
    scanf("%s", perintah);

    while (strcmp(perintah, "EXIT") != 0)
    {
        if (strcmp(perintah, "LOGIN") == 0)
        {
            // printf(">>> LOGIN\n");
            loginPengguna(&db, &status_login, &current_user);
        }
        else if (strcmp(perintah, "REGISTER") == 0)
        {
            // printf(">>> REGISTER\n");
            registerPasien(&db, &status_login);
        }
        else if (strcmp(perintah, "LOGOUT") == 0)
        {
            // printf(">>> LOGOUT\n");
            Logout(&status_login, &current_user);
        }
        else if (strcmp(perintah, "LUPA_PASSWORD") == 0)
        {
            lupaPassword(&db, &status_login);
        }
        else if (strcmp(perintah, "HELP") == 0)
        {
            // printf(">>> HELP\n");
            help(&current_user, &db);
        }
        else if (strcmp(perintah, "LIHAT_DENAH") == 0)
        {
            // printf(">>> LIHAT_DENAH"\n);
            lihatDenah(d, &status_login);
        }
        else if (strcmp(perintah, "LIHAT_RUANGAN") == 0)
        {
            // printf(">>> LIHAT_RUANGAN\n");
            char kode[10] = "";
            scanf("%s", kode);
            lihatDetailRuangan(d, db, kode, &status_login);
        }
        else if (strcmp(perintah, "SAVE") == 0)
        {
            // printf(">>> SAVE\n");
            saveUser(&db, &dp);
        }
        else if (strcmp(perintah, "TAMBAH_DOKTER") == 0)
        {
            tambahDokter(&db, &dd, &current_user, &status_login);
        }
        else if (strcmp(perintah, "PRINT") == 0)
        {
            // === MENAMPILKAN DATA YANG TELAH DIMUAT ===
            printf("=== Seluruh Pengguna ===\n");
            for (int i = 0; i < db.jumlah; i++)
            {
                printf("ID: %d, Username: %s, Role: %s\n",
                       db.pengguna[i].id,
                       db.pengguna[i].username,
                       db.pengguna[i].role);
            }

            printf("\n=== Seluruh Pasien ===\n");
            for (int i = 0; i < dp.jumlah; i++)
            {
                printf("ID: %d, Username: %s, Suhu: %.1f\n",
                       dp.pasien[i].data->id,
                       dp.pasien[i].data->username,
                       dp.pasien[i].suhu_tubuh);
            }

            printf("\n=== Seluruh Dokter ===\n");
            for (int i = 0; i < dd.jumlah; i++)
            {
                printf("ID: %d, Username: %s\n",
                       dd.dokter[i].data->id,
                       dd.dokter[i].data->username);
            }

            printf("\n=== Manager ===\n");
            printf("ID: %d, Username: %s\n",
                   manager.data.id,
                   manager.data.username);
        }
        else
        {
            printf("Perintah tidak dikenali.\n");
        }

        printf("\n>>> ");
        scanf("%s", perintah);
    }

    keluarProgram(&db, &dp, &status_login);
    freeDatabasePengguna(&db);
    freeDatabasePasien(&dp);
    freeDatabaseDokter(&dd);
    return 0;
}
