/* File : matrix_denah.h */
/* ADT Denah Rumah Sakit */

#ifndef MATRIX_DENAH_H
#define MATRIX_DENAH_H

#include "boolean.h"
#include "queue_Pasien.h"
#include "list_Dokter.h"

/* ********** Definisi ADT Ruangan ********** */
typedef struct
{
    Dokter *dokter;
    Queue antrian;
    Queue pasien;
} Ruangan;

/* ********** Definisi ADT Denah ********** */
typedef struct
{
    int baris;
    int kolom;
    int kapasitas_ruangan;
    int kapasitas_antrian;
    Ruangan **grid;
} Denah;

/* ********** Selektor  ********** */
char *dokterDiRuangan(Denah *d, int row, int col);
/* Mengembalikan pointer ke username dokter yang ada di ruangan (row, col) */
/* I.S. Denah d terdefinisi, posisi (row, col) valid dan terdapat dokter di ruangan */
/* F.S. Mengembalikan pointer ke string username dokter di ruangan tersebut */

/* ********** Test Kondisi Ruangan ********** */
boolean isRuanganKosong(Denah *d, int row, int col);
/* Mengembalikan TRUE jika ruangan pada posisi (row, col) kosong (tidak ada dokter) */
/* I.S. Denah d terdefinisi, posisi (row, col) valid dalam grid */
/* F.S. Mengembalikan TRUE jika ruangan kosong, FALSE jika ada dokter */

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username);
/* Mengembalikan TRUE jika ruangan (row, col) ditempati dokter dengan username berbeda dari parameter username */
/* I.S. Denah d terdefinisi, posisi (row, col) valid */
/* F.S. TRUE jika ada dokter di ruangan dan username dokter berbeda dengan parameter; FALSE jika kosong atau sama */

#endif
