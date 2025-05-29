/* File : list_pasien.h */
/* ADT Pasien dan DatabasePasien */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#ifndef LIST_PASIEN_H
#define LIST_PASIEN_H

#include "boolean.h"
#include "list_User.h"
#include "list_Obat.h"
#include "stack_Obat.h"
#include "matrix_Denah.h"

/* ************ ADT Pasien ************ */
typedef struct
{
    Pengguna *data;
    char riwayat_penyakit[50];
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int trombosit;
    Stack perut;
    ListObat inventory;
    int nyawa;
    int status_checkup;
} Pasien;

/* ************ ADT Database Pasien ************ */
typedef struct
{
    Pasien *pasien;
    int jumlah;
    int kapasitas;
} DatabasePasien;

/* ************ Konstruktor ************ */
void createDatabasePasien(DatabasePasien *db_pasien);
/* I.S. sembarang */
/* F.S. Terbentuk database pasien kosong dengan kapasitas awal MAX_CAPACITY dan inventaris serta stack diinisialisasi */

/* ************ Operasi terhadap DatabasePasien ************ */
void adb_dokterNewPasien(DatabasePasien *db_pasien, Pasien pasien_baru);
/* Menambahkan pasien_baru ke database pasien */
/* I.S. database pasien terdefinisi */
/* F.S. pasien_baru ditambahkan ke dalam database. Jika kapasitas penuh, diperbesar secara dinamis */

int searchPasien(DatabasePasien *db_pasien, const char *username);
/* Mengirim indeks pasien berdasarkan username, atau -1 jika tidak ditemukan */

int searchPasienById(DatabasePasien *db_pasien, int id_pasien);
/* Mengirim indeks pasien berdasarkan id, atau IDX_UNDEFF jika tidak ditemukan */

void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, int indeks_pasien);
/* Menghapus pasien dari database dan juga menghapus pengguna terkait di DatabasePengguna */

void deletePasien(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pasien *current_pasien, int indeks_pasien);
/* Menghapus pasien dari ruangan atau antrian (jika ada), lalu menghapus dari database */

/* ************ Pencarian Pasien di Denah ************ */
void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
/* Menyimpan indeks ruangan dan posisi pasien jika ditemukan dalam ruangan */

void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi);
/* Menyimpan indeks ruangan dan posisi pasien jika ditemukan dalam antrian */

int indeksRuanganPasien(Denah *denah_rs, Pasien *current_pasien);
/* Mengembalikan indeks ruangan tempat pasien berada di bagian pasien utama (head), atau IDX_UNDEFF jika tidak ditemukan */

/* ************ Pembersihan ************ */
void freeRiwayatPenyakit(Pasien *p);
/* Mengosongkan riwayat penyakit dari pasien */

void freeDatabasePasien(DatabasePasien *db_pasien);
/* Membebaskan memori yang digunakan oleh database pasien */

#endif
