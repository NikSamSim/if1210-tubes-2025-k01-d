/* File     : list_Penyakit.h */
/* ADT Penyakit dan DatabasePenyakit */
/* Implementasi dalam bahasa C dengan alokasi dinamis */
/* Menyediakan fungsi untuk membuat, membaca dari file, mencari, mencetak, menyimpan, dan membebaskan memori database penyakit */

#ifndef LIST_PENYAKIT_H
#define LIST_PENYAKIT_H

#include "boolean.h"
#include "map_PenyakitObat.h"

#define MAX_CAPACITY 100
#define IDX_UNDEFF -1

/* *** Definisi Type *** */
typedef struct
{
    int id_penyakit;
    char nama_penyakit[50];

    float suhu_tubuh_min;
    float suhu_tubuh_max;

    int tekanan_darah_sistolik_min;
    int tekanan_darah_sistolik_max;

    int tekanan_darah_diastolik_min;
    int tekanan_darah_diastolik_max;

    int detak_jantung_min;
    int detak_jantung_max;

    float saturasi_oksigen_min;
    float saturasi_oksigen_max;

    float kadar_gula_darah_min;
    float kadar_gula_darah_max;

    float berat_badan_min;
    float berat_badan_max;

    int tinggi_badan_min;
    int tinggi_badan_max;

    int kadar_kolesterol_min;
    int kadar_kolesterol_max;

    int trombosit_min;
    int trombosit_max;
} Penyakit;

typedef struct
{
    Penyakit *data; /* pointer ke array dinamis Penyakit */
    int jumlah;     /* jumlah elemen efektif */
    int kapasitas;  /* kapasitas maksimum array */
} DatabasePenyakit;

/* ************ Konstruktor ************ */
void createDatabasePenyakit(DatabasePenyakit *db_penyakit);
/* I.S. sembarang */
/* F.S. terbentuk DatabasePenyakit kosong dengan kapasitas MAX_CAPACITY */

/* ************ Operasi Pencarian ************ */
int searchPenyakitByNama(DatabasePenyakit *db_penyakit, const char *nama_penyakit);
/* Mencari indeks penyakit berdasarkan nama, mengembalikan IDX_UNDEFF jika tidak ditemukan */

int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int idx);
/* Mencari indeks penyakit di map obat-penyakit berdasarkan indeks penyakit */

int searchPenyakitDiMapById(MapObatPenyakit *map, int id_penyakit);
/* Mencari indeks penyakit di map obat-penyakit berdasarkan id penyakit */

/* ************ Operasi Output ************ */
void printPenyakit(DatabasePenyakit db_penyakit);
/* Mencetak daftar penyakit yang ada */

/* ************ Dealokasi ************ */
void freeDatabasePenyakit(DatabasePenyakit *db_penyakit);
/* Membebaskan memori yang dialokasikan untuk DatabasePenyakit */

#endif