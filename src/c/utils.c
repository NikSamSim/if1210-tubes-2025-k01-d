#include <stdio.h>
#include <string.h>
#include "function.h"
#include "adt.h"

int hitungManager(Manager *manager)
{
    return (strlen(manager->data.username) > 0) ? 1 : 0;
}

int hitungDokter(DatabaseDokter *db_dokter)
{
    return db_dokter->jumlah;
}

int hitungPasien(DatabasePasien *db_pasien)
{
    return db_pasien->jumlah;
}

void helpFootnote()
{
    printf("Footnote:\n");
    printf("    1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("    2. Jangan lupa untuk memasukkan input yang valid\n");
}

void helpGuest()
{
    printf("\n=========== HELP ===========\n\n");
    printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
    printf("    1. LOGIN   : Masuk ke dalam akun yang sudah terdaftar\n");
    printf("    2. REGISTER: Membuat akun baru\n\n");
    helpFootnote();
}

void helpManager(char *username,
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
    helpFootnote();
}

void helpDokter(char *username)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Halo Dokter %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT   : Keluar dari akun\n");
    printf("    2. DIAGNOSIS: Melakukan diagnosis pasien\n");
    printf("    3. NGOBATIN : Memberikan obat kepada pasien\n\n");
    helpFootnote();
}

void helpPasien(char *username)
{
    printf("\n=========== HELP ===========\n\n");
    printf("Selamat datang, Pasien %s. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", username);
    printf("    1. LOGOUT         : Keluar dari akun\n");
    printf("    2. DAFTAR_CHECKUP : Mendaftarkan diri untuk check-up\n");
    printf("    3. ANTRIAN        : Melihat status antrian\n\n");
    helpFootnote();
}

void help(Pengguna *current_user,
          Manager *manger,
          DatabaseDokter *db_dokter,
          DatabasePasien *db_pasien)
{
    if (strcmp(current_user->role, "") == 0)
    {
        helpGuest();
    }
    else if (strcmp(current_user->role, "manager") == 0)
    {
        helpManager(current_user->username, manger, db_dokter, db_pasien);
    }
    else if (strcmp(current_user->role, "dokter") == 0)
    {
        helpDokter(current_user->username);
    }
    else if (strcmp(current_user->role, "pasien") == 0)
    {
        helpPasien(current_user->username);
    }
}

void parseCSVField(char *dest, FILE *fp, char delimiter)
{
    int i = 0;
    char c;
    while ((c = fgetc(fp)) != delimiter && c != '\n' && c != EOF)
    {
        dest[i++] = c;
    }
    dest[i] = '\0';
}

unsigned long long seed = 1;

const unsigned long long a = 1664525;
const unsigned long long c = 1013904223;
const unsigned long long m = 4294967296;

unsigned int nextRandom()
{
    seed = (a * seed + c) % m;
    return (unsigned int)seed;
}

int randomNumber(int batas_bawah, int batas_atas)
{
    if (batas_bawah > batas_atas)
    {
        int temp = batas_bawah;
        batas_bawah = batas_atas;
        batas_atas = temp;
    }

    unsigned int r = nextRandom();
    return batas_bawah + (r % (batas_atas - batas_bawah + 1));
}
