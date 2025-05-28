#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/function.h"
#include "header/adt.h"
#include "header/boolean.h"

int main(int argc, char *argv[])
{
    // Input Folder Buka
    if (argc < 2)
    {
        printf("\nTidak ada nama folder yang diberikan!\n");
        printf("Usage : ./main <<nama_folder>>\n");
        return 1;
    }

    char *nama_folder_buka = argv[1];

    // Membuat Database
    DatabasePengguna db;
    DatabasePasien dp;
    DatabaseDokter dd;
    DatabaseObat dob;
    DatabasePenyakit dpy;
    MapObatPenyakit dbOP;

    // Inisialisasi Variabel Objek
    Manager manager;
    Pengguna current_user;
    Denah d;
    boolean status_login = FALSE;

    // Inisialisasi Pengguna Aktif
    current_user.id = 0;
    strcpy(current_user.username, "");
    strcpy(current_user.password, "");
    strcpy(current_user.role, "");

    // Inisialisasi Database Awal
    createDatabaseObat(&dob);
    createDatabasePenyakit(&dpy);

    // initMapObatPenyakit(&dbOP);
    createDatabaseUser(&db);
    createDatabasePasien(&dp);
    createDatabaseDokter(&dd);

    // D03 - Load
    printf("Loading...\n");
    loadFiles(nama_folder_buka, &d, &db, &dp, &dd, &dob, &dpy, &dbOP, &manager);
    printf("\n");

    nimonsHi();
    nimonsHospital();
    printf("Selamat datang kembali di Rumah Sakit Nimons!\n");
    printf("Tekan ENTER untuk melanjutkan...");
    while (getchar() != '\n')
        ;
    clearScreen();

    // Masukan Perintah
    char perintah[20];

    while (1)
    {
        nimonsHospital();

        if (!status_login)
            fiturBelumLogin();
        else if (strcmp(current_user.role, "pasien") == 0)
            fiturPasien();
        else if (strcmp(current_user.role, "dokter") == 0)
            fiturDokter();
        else if (strcmp(current_user.role, "manager") == 0)
            fiturManager();

        printf("\n");
        perintahPage();
        printf(">>> ");
        fgets(perintah, sizeof(perintah), stdin);
        perintah[strcspn(perintah, "\n")] = 0;

        // FO1 - Login
        if (strcmp(perintah, "LOGIN") == 0)
        {
            loginPengguna(&db, &status_login, &current_user);
            clearInputBuffer();
        }
        // F02 - Register Pasien
        else if (strcmp(perintah, "REGISTER") == 0)
        {
            registerPasien(&db, &dp, &status_login);
            clearInputBuffer();
        }
        // F03 - Logout
        else if (strcmp(perintah, "LOGOUT") == 0)
        {
            logout(&status_login, &current_user);
        }
        // F04 - Lupa Password
        else if (strcmp(perintah, "LUPA_PASSWORD") == 0)
        {
            lupaPassword(&db, &status_login);
            clearInputBuffer();
        }
        // F05 - Menu & Help
        else if (strcmp(perintah, "HELP") == 0)
        {
            help(&current_user, &manager, &dd, &dp);
        }
        // F06 - Denah Rumah Sakit
        else if (strcmp(perintah, "LIHAT_DENAH") == 0)
        {
            lihatDenah(d, &status_login);
        }
        else if (strcmp(perintah, "LIHAT_RUANGAN") == 0)
        {
            lihatDetailRuangan(d, db, &status_login);
            clearInputBuffer();
        }
        // F07 - Lihat User
        else if (strcmp(perintah, "LIHAT_USER") == 0)
        {
            lihatUser(&db, &dp, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "LIHAT_PASIEN") == 0)
        {
            lihatPasien(&db, &dp, current_user);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "LIHAT_DOKTER") == 0)
        {
            lihatDokter(&dd, current_user);
            clearInputBuffer();
        }
        // F08 - Cari User
        else if (strcmp(perintah, "CARI_USER") == 0)
        {
            cariUser(&db, &dp, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "CARI_PASIEN") == 0)
        {
            cariPasien(&dp, &current_user);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "CARI_DOKTER") == 0)
        {
            cariDokter(&dd, &current_user);
            clearInputBuffer();
        }
        // F09 - Lihat Antrian
        else if (strcmp(perintah, "LIHAT_SEMUA_ANTRIAN") == 0)
        {
            lihatSeluruhAntrian(d, db, dp, &current_user);
            clearInputBuffer();
        }
        // F10 - Tambah Dokter
        else if (strcmp(perintah, "TAMBAH_DOKTER") == 0)
        {
            tambahDokter(&db, &dd, &current_user, &status_login);
        }
        else if (strcmp(perintah, "ASSIGN_DOKTER") == 0)
        {
            assignDokter(&d, &dd, &current_user, &status_login);
            clearInputBuffer();
        }
        // F11 - Diagnosis
        else if (strcmp(perintah, "DIAGNOSIS") == 0)
        {
            diagnosisPasien(&current_user, &d, &dd, &dp, &dpy);
        }
        // F12 - Ngobatin
        else if (strcmp(perintah, "NGOBATIN") == 0)
        {
            ngobatin(&current_user, &d, dd, &dpy, &dp, &dbOP);
        }
        // F13 - Aku boleh pulang ga, dok 🥹 ?
        else if (strcmp(perintah, "PULANGDOK") == 0)
        {
            pulangDok(&d, &dbOP, &dpy, &dp, &current_user, &status_login);
        }
        // F14 - Daftar Check-Up (Belum Ada)
        else if (strcmp(perintah, "DAFTAR_CHECKUP") == 0)
        {
            daftarCheckup(&d, &db, &dp, &current_user, &status_login);
            clearInputBuffer();
        }
        // F15 - Antrian Saya! (Belum Ada)
        else if (strcmp(perintah, "ANTRIAN") == 0)
        {
            antrianSaya(d, dp, &current_user, &status_login);
        }
        // F16 - Minum Obat
        else if (strcmp(perintah, "MINUM_OBAT") == 0)
        {
            minumObat(&d, &dbOP, &db, &dpy, &dp, &current_user, &status_login);
        }
        // F17 - Minum Penawar
        else if (strcmp(perintah, "PENAWAR") == 0)
        {
            minumPenawar(&dp, &current_user, &status_login);
        }
        // D04 - Save
        else if (strcmp(perintah, "SAVE") == 0)
        {
            saveFiles(&d, &db, &dp, &dd, &dpy, &dob, &dbOP, &manager);
            clearInputBuffer();
        }
        // F18 - Exit
        else if (strcmp(perintah, "EXIT") == 0)
        {
            keluarProgram(&d, &db, &dp, &dd, &dpy, &dob, &dbOP, &manager, &status_login);
            clearInputBuffer();
            printf("\nTekan ENTER untuk melanjutkan...");
            while (getchar() != '\n')
                ;
            break;
        }
        // B06 - Mainin Antrian
        else if (strcmp(perintah, "SKIP_ANTRIAN") == 0)
        {
            skipAntrian(&d, &db, &dp, &current_user, &status_login);
        }
        else if (strcmp(perintah, "CANCEL_ANTRIAN") == 0)
        {
            cancelAntrian(&d, &db, &dp, &current_user, &status_login);
        }
        // BXX - Kreativitas
        else if (strcmp(perintah, "LIHAT_AKUN") == 0)
        {
            lihatAkun(&db, &dp, &current_user, &status_login);
        }
        else
        {
            printf("Perintah tidak dikenali.\n");
        }

        printf("\nTekan ENTER untuk melanjutkan...");
        while (getchar() != '\n')
            ;
        clearScreen();
    }

    clearScreen();
    thankYou();
    nimonsBye();

    freeDatabaseDokter(&dd);
    freeDatabasePasien(&dp);
    freeDatabasePengguna(&db);

    freeDatabasePengguna(&db);
    freeDatabasePasien(&dp);
    freeDatabaseDokter(&dd);
    freeDatabaseObat(&dob);
    freeDatabasePenyakit(&dpy);

    return 0;
}