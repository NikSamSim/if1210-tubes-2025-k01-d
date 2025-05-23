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
    DatabaseObat dob;
    DatabasePenyakit dpy;
    MapObatPenyakit dbOP;
    Manager manager;
    Pengguna current_user;
    Denah d;
    boolean status_login = FALSE;

    // Inisialisasi Pengguna Aktif
    current_user.id = 0;
    strcpy(current_user.username, "");
    strcpy(current_user.password, "");
    strcpy(current_user.role, "");

    initDatabaseObat(&dob);
    initDatabasePenyakit(&dpy);
    initMapObatPenyakit(&dbOP);

    createDatabaseUser(&db);
    createDatabasePasien(&dp);
    createDatabaseDokter(&dd);

    loadFiles(nama_folder_buka, &d, &db, &dp, &dd, &dob, &dpy, &dbOP, &manager);

    printObat(dob);
    printPenyakit(dpy);
    printMapObatPenyakit(&dbOP);

    welcomePage();
    perintahPage();

    char perintah[20];
    printf(">>> ");
    scanf("%s", perintah);

    while (strcmp(perintah, "EXIT") != 0)
    {
        if (strcmp(perintah, "LOGIN") == 0)
        {
            loginPengguna(&db, &status_login, &current_user);
        }
        else if (strcmp(perintah, "LIHAT_PENGGUNA") == 0)
        {
            printDataPengguna(&db, &dp);
        }
        else if (strcmp(perintah, "LIHAT_AKUN") == 0)
        {
            lihatAkun(&current_user, &status_login);
        }
        else if (strcmp(perintah, "REGISTER") == 0)
        {
            registerPasien(&db, &status_login);
        }
        else if (strcmp(perintah, "HELP") == 0)
        {
            help(&current_user, &manager, &dd, &dp);
        }
        else if (strcmp(perintah, "LIHAT_DENAH") == 0)
        {
            lihatDenah(d, &status_login);
        }
        else if (strcmp(perintah, "LIHAT_SEMUA_ANTRIAN") == 0)
        {
            lihatSeluruhAntrian(d, db, &current_user);
        }
        else if (strcmp(perintah, "LIHAT_RUANGAN") == 0)
        {
            char kode[10] = "";
            scanf("%s", kode);
            lihatDetailRuangan(d, db, kode, &status_login);
        }
        else if (strcmp(perintah, "LOGOUT") == 0)
        {
            logout(&status_login, &current_user);
        }
        else if (strcmp(perintah, "LUPA_PASSWORD") == 0)
        {
            lupaPassword(&db, &status_login);
        }
        else if (strcmp(perintah, "SAVE") == 0)
        {
            saveFiles(&db, &dp, &dpy, &dob, &dbOP);
        }
        else if (strcmp(perintah, "CARI_USER") == 0)
        {
            cariUser(&db, &dp, &current_user);
        }
        else if (strcmp(perintah, "CARI_PASIEN") == 0)
        {
            cariPasien(&dp, &current_user);
        }
        else if (strcmp(perintah, "CARI_DOKTER") == 0)
        {
            cariDokter(&dd, &current_user);
        }
        else if (strcmp(perintah, "TAMBAH_DOKTER") == 0)
        {
            tambahDokter(&db, &dd, &current_user, &status_login);
        }
        else if (strcmp(perintah, "ASSIGN_DOKTER") == 0)
        {
            assignDokter(&d, &dd, &current_user, &status_login);
        }
        else if (strcmp(perintah, "PRINT_DOKTER") == 0)
        {
            printDokter(&dd);
        }
        else if (strcmp(perintah, "LIHAT_USER") == 0)
        {
            lihatUser(&db, &dp);
        }
        else if (strcmp(perintah, "LIHAT_PASIEN") == 0)
        {
            if (status_login && strcmp(current_user.role, "manager") == 0)
                lihatPasien(&db, &dp);
            else
                printf("Fitur ini hanya dapat diakses oleh Manager.\n");
        }
        else if (strcmp(perintah, "LIHAT_DOKTER") == 0)
        {
            if (status_login && strcmp(current_user.role, "manager") == 0)
                lihatDokter(&db);
            else
                printf("Fitur ini hanya dapat diakses oleh Manager.\n");
        }
        else if (strcmp(perintah, "PRINT_INVENTORY") == 0)
        {
            printInventory(&db, &dp, &current_user, &status_login);
        }
        else if (strcmp(perintah, "PULANGDOK") == 0)
        {
            pulangDok(&dbOP, &dpy, &dp, &current_user, &status_login);
        }
        else if(strcmp(perintah, "NGOBATIN") == 0){
            ngobatin(&current_user, &d, dd, dpy, &dp, dbOP);
        }
        else if (strcmp(perintah, "MINUM_OBAT") == 0)
        {
            minumObat(&dbOP, &dpy, &dp, &current_user, &status_login);
        }
        else if (strcmp(perintah, "PENAWAR") == 0)
        {
            minumPenawar(&dp, &current_user, &status_login);
        }
        else if (strcmp(perintah, "PRINT") == 0)
        {
            for (int i = 0; i < db.jumlah; i++)
            {
                printf("%d %s %s\n", db.pengguna[i].id, db.pengguna[i].username, db.pengguna[i].password);
            }
        }
        else
        {
            printf("Perintah tidak dikenali.\n");
        }

        printf("\n>>> ");
        scanf("%s", perintah);
    }

    keluarProgram(&db, &dp, &dpy, &dob, &dbOP, &status_login);
    freeDatabasePengguna(&db);
    freeDatabasePasien(&dp);
    freeDatabaseDokter(&dd);
    freeDatabaseObat(&dob);
    freeDatabasePenyakit(&dpy);
    return 0;
}