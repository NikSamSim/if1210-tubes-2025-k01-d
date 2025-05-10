#include <stdio.h>
#include "function.h"

int hitungRole(DatabasePengguna *db, const char *role_type)
{
    int count = 0;
    for (int i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->pengguna[i].role, role_type) == 0)
        {
            count++;
        }
    }

    return count;
}

void HelpFootnote()
{
    printf("Footnote:\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

void HelpGuest()
{
    printf("=========== HELP ===========\n\n");
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
    printf("    1. LOGIN   : Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n\n");
    HelpFootnote();
}

void HelpManager(char *username, DatabasePengguna *db)
{
    printf("=========== HELP ===========\n\n");
    printf("Halo Manager %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT        : Keluar dari akun\n");
    printf("    2. TAMBAH_DOKTER : Mendaftarkan dokter baru ke sistem\n");
    printf("    3. LIHAT_USER    : Melihat daftar pengguna\n");
    printf("    - Total Manager : %d\n", hitungRole(db, "manager"));
    printf("    - Total Dokter  : %d\n", hitungRole(db, "dokter"));
    printf("    - Total Pasien  : %d\n", hitungRole(db, "pasien"));
    printf("\n");
    HelpFootnote();
}

void HelpDokter(char *username)
{
    printf("=========== HELP ===========\n\n");
    printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT   : Keluar dari akun\n");
    printf("    2. DIAGNOSIS: Melakukan diagnosis pasien\n");
    printf("    3. NGOBATIN : Memberikan obat kepada pasien\n\n");
    HelpFootnote();
}

void HelpPasien(char *username)
{
    printf("=========== HELP ===========\n\n");
    printf("Selamat datang, Pasien %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT         : Keluar dari akun\n");
    printf("    2. DAFTAR_CHECKUP : Mendaftar pemeriksaan dokter\n");
    printf("    3. ANTRIAN        : Melihat status antrian\n\n");
    HelpFootnote();
}

void Help(Pengguna *current_user, DatabasePengguna *db)
{
    if (strcmp(current_user->role, "") == 0)
    {
        HelpGuest();
    }
    else if (strcmp(current_user->role, "manager") == 0)
    {
        HelpManager(current_user->username, db);
    }
    else if (strcmp(current_user->role, "dokter") == 0)
    {
        HelpDokter(current_user->username);
    }
    else if (strcmp(current_user->role, "pasien") == 0)
    {
        HelpPasien(current_user->username);
    }
}