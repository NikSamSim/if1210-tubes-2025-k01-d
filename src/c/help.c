#include <stdio.h>
#include <string.h>
#include "function.h"
#include "adt.h"

int hitungManager(Manager *mgr) {
    return (strlen(mgr->data.username) > 0) ? 1 : 0;
}

int hitungDokter(DatabaseDokter *dd) {
    return dd->jumlah;
}

int hitungPasien(DatabasePasien *dp) {
    return dp->jumlah;
}

void HelpFootnote() {
    printf("Footnote:\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

void HelpGuest() {
    printf("\n=========== HELP ===========\n\n");
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
    printf("    1. LOGIN   : Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n\n");
    HelpFootnote();
}

void HelpManager(char *username,
                 Manager *mgr,
                 DatabaseDokter *dd,
                 DatabasePasien *dp)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Manager %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT        : Keluar dari akun\n");
    printf("    2. TAMBAH_DOKTER : Mendaftarkan dokter baru ke sistem\n");
    printf("    3. LIHAT_USER    : Melihat daftar pengguna\n\n");
    printf("    - Total Manager : %d\n", hitungManager(mgr));
    printf("    - Total Dokter  : %d\n", hitungDokter(dd));
    printf("    - Total Pasien  : %d\n", hitungPasien(dp));
    HelpFootnote();
}

void HelpDokter(char *username) {
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT   : Keluar dari akun\n");
    printf("    2. DIAGNOSIS: Melakukan diagnosis pasien\n");
    printf("    3. NGOBATIN : Memberikan obat kepada pasien\n\n");
    HelpFootnote();
}

void HelpPasien(char *username) {
    printf("\n=========== HELP ===========\n\n");
    printf("Selamat datang, Pasien %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT         : Keluar dari akun\n");
    printf("    2. DAFTAR_CHECKUP : Mendaftarkan diri untuk check-up\n");
    printf("    3. ANTRIAN        : Melihat status antrian\n\n");
    HelpFootnote();
}

void Help(Pengguna *current_user,
          Manager *mgr,
          DatabaseDokter *dd,
          DatabasePasien *dp)
{
    if (strcmp(current_user->role, "") == 0) {
        HelpGuest();
    }
    else if (strcmp(current_user->role, "manager") == 0) {
        HelpManager(current_user->username, mgr, dd, dp);
    }
    else if (strcmp(current_user->role, "dokter") == 0) {
        HelpDokter(current_user->username);
    }
    else if (strcmp(current_user->role, "pasien") == 0) {
        HelpPasien(current_user->username);
    }
}
