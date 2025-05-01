#include <stdio.h>
#include "function.h"

/*HELP */
void help(pengguna *current) {
    printf("========== HELP ==========\n");
    if (current == NULL) {
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("     1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("     2. REGISTER: Membuat akun baru\n");
    } else if (current->status == MANAGER) {
        printf("Halo Manager %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", current->username);
        printf("     1. LOGOUT: Keluar dari akun\n");
        printf("     2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        printf("     3. LIHAT_USER: Melihat daftar pengguna (dokter & pasien)\n");
    } else if (current->status == DOKTER) {
        printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", current->username);
        printf("     1. LOGOUT: Keluar dari akun\n");
        printf("     2. DIAGNOSIS: Melakukan diagnosis pasien\n");
        printf("     3. NGOBATIN: Memberikan obat kepada pasien\n");
    } else if (current->status == PASIEN) {
        printf("Selamat datang, %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n", current->username);
        printf("     1. LOGOUT: Keluar dari akun\n");
        printf("     2. DAFTAR_CHECKUP: Mendaftar pemeriksaan dokter\n");
        printf("     3. ANTRIAN: Melihat status antrian\n");
    }

    printf("Footnote:\n");
    printf("     1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("     2. Jangan lupa untuk memasukkan input yang valid\n");
}
