/* File : list_dokter.h */
/* ADT Dokter dan DatabaseDokter */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#ifndef LIST_DOKTER_H
#define LIST_DOKTER_H

#include "boolean.h"
#include "list_User.h"
#include "list_Obat.h"
#include "stack_Obat.h"
#include "matrix_Denah.h"

#define IDX_UNDEFF -1

/* ********** Definisi ADT Dokter ********** */
typedef struct
{
    Pengguna *data;
    int ruang;
    int aura;
} Dokter;

/* ********** Definisi ADT DatabaseDokter ********** */
typedef struct
{
    Dokter *dokter;
    int jumlah;
    int kapasitas;
} DatabaseDokter;

/* ************ Konstruktor ************ */
void createDatabaseDokter(DatabaseDokter *db_dokter);
/* I.S. sembarang */
/* F.S. Terbentuk database dokter kosong dengan kapasitas awal MAX_CAPACITY */

/* ************ Getter ************ */
int ruanganDokter(DatabaseDokter *db_dokter, int i);
/* Mengembalikan indeks linear ruangan tempat dokter ke-i berada */

char *ruanganDokterStr(Denah *d, DatabaseDokter *db_dokter, int i);
/* Mengembalikan string posisi ruangan dokter ke-i dalam format 'A1', 'B3', dst, atau "-" jika belum punya ruangan */

/* ************ Operasi terhadap Database ************ */
void addNewDokter(DatabaseDokter *db_dokter, Pengguna p);
/* Menambahkan dokter baru ke database berdasarkan data Pengguna */
/* I.S. db_dokter terdefinisi */
/* F.S. Dokter baru ditambahkan ke database. Jika kapasitas penuh, diperbesar secara dinamis */

int searchDokterByUsername(DatabaseDokter *db_dokter, const char *username);
/* Mengirim indeks dokter dengan username yang sesuai, atau IDX_UNDEFF jika tidak ditemukan */

int searchDokterById(DatabaseDokter *db_dokter, int id_dokter);
/* Mengirim indeks dokter dengan ID yang sesuai, atau IDX_UNDEFF jika tidak ditemukan */

int searchRuanganDokter(Denah *denah_rs, Pengguna *current_user);
/* Mengirim indeks linear ruangan tempat dokter berada berdasarkan pengguna saat ini,
   atau IDX_UNDEFF jika tidak ditemukan */

/* ************ Dealokasi ************ */
void freeDatabaseDokter(DatabaseDokter *db_dokter);
/* Membebaskan memori dinamis yang digunakan oleh database dokter */
/* I.S. db_dokter terdefinisi */
/* F.S. Memori dibebaskan dan pointer diset ke NULL */

#endif