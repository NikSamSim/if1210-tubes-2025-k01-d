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
    DatabasePengguna db_pengguna;
    DatabasePasien db_pasien;
    DatabaseDokter db_dokter;
    DatabaseObat dob;
    DatabasePenyakit db_penyakit;
    MapObatPenyakit db_penggunaOP;

    // Inisialisasi Variabel Objek
    Manager manager;
    Pengguna current_user;
    Denah d;
    // Queue q;
    boolean status_login = FALSE;

    // Inisialisasi Pengguna Aktif
    current_user.id = 0;
    strcpy(current_user.username, "");
    strcpy(current_user.password, "");
    strcpy(current_user.role, "");

    // Inisialisasi Database Awal
    createDatabaseObat(&dob);
    createDatabasePenyakit(&db_penyakit);

    // initMapObatPenyakit(&db_penggunaOP);
    createDatabaseUser(&db_pengguna);
    createDatabasePasien(&db_pasien);
    createDatabaseDokter(&db_dokter);

    // D03 - Load
    printf("Loading...\n");
    loadFiles(nama_folder_buka, &d, &db_pengguna, &db_pasien, &db_dokter, &dob, &db_penyakit, &db_penggunaOP, &manager);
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
            loginPengguna(&db_pengguna, &status_login, &current_user);
        }
        // F02 - Register Pasien
        else if (strcmp(perintah, "REGISTER") == 0)
        {
            registerPasien(&db_pengguna, &db_pasien, &status_login);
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
            lupaPassword(&db_pengguna, &status_login, current_user);
            clearInputBuffer();
        }
        // F05 - Menu & Help
        else if (strcmp(perintah, "HELP") == 0)
        {
            help(&current_user, &manager, &db_dokter, &db_pasien);
        }
        // F06 - Denah Rumah Sakit
        else if (strcmp(perintah, "LIHAT_DENAH") == 0)
        {
            lihatDenah(d, &status_login);
        }
        else if (strcmp(perintah, "LIHAT_RUANGAN") == 0)
        {
            lihatDetailRuangan(d, db_pengguna, &status_login);
            clearInputBuffer();
        }
        // F07 - Lihat User
        else if (strcmp(perintah, "LIHAT_USER") == 0)
        {
            lihatUser(&db_pengguna, &db_pasien, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "LIHAT_PASIEN") == 0)
        {
            lihatPasien(&db_pengguna, &db_pasien, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "LIHAT_DOKTER") == 0)
        {
            lihatDokter(&db_dokter, &current_user, &status_login);
            clearInputBuffer();
        }
        // F08 - Cari User
        else if (strcmp(perintah, "CARI_USER") == 0)
        {
            cariUser(&db_pengguna, &db_pasien, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "CARI_PASIEN") == 0)
        {
            cariPasien(&db_pasien, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "CARI_DOKTER") == 0)
        {
            cariDokter(&db_dokter, &current_user, &status_login);
            clearInputBuffer();
        }
        // F09 - Lihat Antrian
        else if (strcmp(perintah, "LIHAT_SEMUA_ANTRIAN") == 0)
        {
            lihatSeluruhAntrian(d, db_pengguna, db_pasien, &current_user, &status_login);
            clearInputBuffer();
        }
        // F10 - Tambah Dokter
        else if (strcmp(perintah, "TAMBAH_DOKTER") == 0)
        {
            tambahDokter(&db_pengguna, &db_dokter, &current_user, &status_login);
        }
        else if (strcmp(perintah, "ASSIGN_DOKTER") == 0)
        {
            assignDokter(&d, &db_dokter, &current_user, &status_login);
            clearInputBuffer();
        }
        // F11 - Diagnosis
        else if (strcmp(perintah, "DIAGNOSIS") == 0)
        {
            diagnosisPasien(&d, &db_dokter, &db_pasien, &db_penyakit, &current_user, &status_login);
        }
        // F12 - Ngobatin
        else if (strcmp(perintah, "NGOBATIN") == 0)
        {
            ngobatin(&current_user, &d, &db_dokter, &db_penyakit, &db_pasien, &db_penggunaOP, &status_login);
        }
        // F13 - Aku boleh pulang ga, dok 🥹 ?
        else if (strcmp(perintah, "PULANGDOK") == 0)
        {
            pulangDok(&d, &db_penggunaOP, &db_penyakit, &db_pasien, &current_user, &status_login);
        }
        // F14 - Daftar Check-Up (Belum Ada)
        else if (strcmp(perintah, "DAFTAR_CHECKUP") == 0)
        {
            daftarCheckup(&d, &db_pengguna, &db_pasien, &db_dokter, &current_user, &manager, &status_login);
        }
        // F15 - Antrian Saya! (Belum Ada)
        else if (strcmp(perintah, "ANTRIAN") == 0)
        {
            antrianSaya(d, db_pasien, &current_user, &status_login);
        }
        // F16 - Minum Obat
        else if (strcmp(perintah, "MINUM_OBAT") == 0)
        {
            minumObat(&d, &db_penggunaOP, &db_pengguna, &db_penyakit, &db_pasien, &current_user, &status_login);
        }
        // F17 - Minum Penawar
        else if (strcmp(perintah, "PENAWAR") == 0)
        {
            minumPenawar(&db_pasien, &current_user, &status_login);
        }
        // D04 - Save
        else if (strcmp(perintah, "SAVE") == 0)
        {
            saveFiles(&d, &db_pengguna, &db_pasien, &db_dokter, &db_penyakit, &dob, &db_penggunaOP, &manager);
            clearInputBuffer();
        }
        // F18 - Exit
        else if (strcmp(perintah, "EXIT") == 0)
        {
            keluarProgram(&d, &db_pengguna, &db_pasien, &db_dokter, &db_penyakit, &dob, &db_penggunaOP, &manager, &status_login);
            printf("\nTekan ENTER untuk melanjutkan...");
            while (getchar() != '\n')
                ;
            break;
        }
        // B02 - Denah Dinamis
        else if (strcmp(perintah, "UBAH_DENAH") == 0)
        {
            ubahDenah(&d, &db_dokter, &current_user, &status_login);
            clearInputBuffer();
        }
        else if (strcmp(perintah, "PINDAH_DOKTER") == 0)
        {
            pindahDokter(&d, &current_user, &status_login);
            clearInputBuffer();
        }
        // B04 - Banarich
        else if (strcmp(perintah, "LIHAT_DOMPET") == 0)
        {
            lihatDompet(&current_user, &status_login);
        }
        else if (strcmp(perintah, "LIHAT_FINANSIAL") == 0)
        {
            lihatFinansial(&current_user, &manager, &status_login);
        }
        else if (strcmp(perintah, "GACHA_GAMING") == 0)
        {
            gachaGaming(&current_user, &status_login);
        }
        // B06 - Mainin Antrian
        else if (strcmp(perintah, "SKIP_ANTRIAN") == 0)
        {
            skipAntrian(&d, &db_pengguna, &db_pasien, &current_user, &status_login);
        }
        else if (strcmp(perintah, "CANCEL_ANTRIAN") == 0)
        {
            cancelAntrian(&d, &db_pengguna, &db_pasien, &current_user, &status_login);
        }
        // BXX - Kreativitas
        else if (strcmp(perintah, "LIHAT_AKUN") == 0)
        {
            lihatAkun(&db_pengguna, &db_pasien, &current_user, &status_login);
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

    freeDatabaseDokter(&db_dokter);
    freeDatabasePasien(&db_pasien);
    freeDatabasePengguna(&db_pengguna);

    freeDatabasePengguna(&db_pengguna);
    freeDatabasePasien(&db_pasien);
    freeDatabaseDokter(&db_dokter);
    freeDatabaseObat(&dob);
    freeDatabasePenyakit(&db_penyakit);

    return 0;
}
