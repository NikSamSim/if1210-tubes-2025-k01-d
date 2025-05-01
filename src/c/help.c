#include <stdio.h>
#include "function.h"

void HelpFootnote() {
    printf("Footnote:\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

void HelpGuest() {
    printf("=========== HELP ===========\n\n");
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
    printf("    1. LOGIN   : Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n\n");
    HelpFootnote();
}

void HelpManager(char *username) {
    printf("=========== HELP ===========\n\n");
    printf("Halo Manager %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT        : Keluar dari akun\n");
    printf("    2. TAMBAH_DOKTER : Mendaftarkan dokter baru ke sistem\n");
    printf("    3. LIHAT_USER    : Melihat daftar pengguna\n\n");
    HelpFootnote();
}

void HelpDokter(char *username) {
    printf("=========== HELP ===========\n\n");
    printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT   : Keluar dari akun\n");
    printf("    2. DIAGNOSIS: Melakukan diagnosis pasien\n");
    printf("    3. NGOBATIN : Memberikan obat kepada pasien\n\n");
    HelpFootnote();
}

void HelpPasien(char *username) {
    printf("=========== HELP ===========\n\n");
    printf("Selamat datang, %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT         : Keluar dari akun\n");
    printf("    2. DAFTAR_CHECKUP : Mendaftar pemeriksaan dokter\n");
    printf("    3. ANTRIAN        : Melihat status antrian\n\n");
    HelpFootnote();
}

void Help(pengguna *current) {
    if (current == NULL) {
        HelpGuest();
    } else if (current->status == MANAGER) {
        HelpManager(current->username);
    } else if (current->status == DOKTER) {
        HelpDokter(current->username);
    } else if (current->status == PASIEN) {
        HelpPasien(current->username);
    }
}
