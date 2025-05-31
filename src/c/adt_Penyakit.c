/* File     : adt_Penyakit.c */
/* ADT Penyakit dan DatabasePenyakit */
/* Implementasi dalam bahasa C dengan alokasi dinamis */
/* Menyediakan fungsi untuk membuat, membaca dari file, mencari, mencetak, menyimpan, dan membebaskan memori database penyakit */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. terbentuk DatabasePenyakit kosong dengan kapasitas MAX_CAPACITY */
void createDatabasePenyakit(DatabasePenyakit *db_pengguna)
{
    db_pengguna->data = (Penyakit *)malloc(sizeof(Penyakit) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

/* ************ Operasi Pencarian ************ */

/* Mencari indeks penyakit berdasarkan nama, mengembalikan IDX_UNDEFF jika tidak ditemukan */
int searchPenyakitByNama(DatabasePenyakit *db_penyakit, const char *nama_penyakit)
{
    for (int i = 0; i < db_penyakit->jumlah; i++)
    {
        if (strcmp(db_penyakit->data[i].nama_penyakit, nama_penyakit) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mencari indeks penyakit di map obat-penyakit berdasarkan indeks penyakit */
int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int idx)
{
    for (int i = 0; i < m->nEff; i++)
    {
        if (m->data[i].id_penyakit == idx)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mencari indeks penyakit di map obat-penyakit berdasarkan id penyakit */
int searchPenyakitDiMapById(MapObatPenyakit *map, int id_penyakit)
{
    for (int i = 0; i < map->nEff; i++)
    {
        if (map->data[i].id_penyakit == id_penyakit)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* ************ Operasi Output ************ */

/* Mencetak daftar penyakit yang ada */
void printPenyakit(DatabasePenyakit db_pengguna)
{
    printf("\n");
    printf("=========== DAFTAR PENYAKIT ===========\n");
    printf("| ID | Nama Penyakit       | Suhu (°C)     | Sistolik (mmHg) |\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < db_pengguna.jumlah; i++)
    {
        printf("| %-2d | %-20s | %.1f - %.1f | %3d - %3d        |\n",
               db_pengguna.data[i].id_penyakit,
               db_pengguna.data[i].nama_penyakit,
               db_pengguna.data[i].suhu_tubuh_min,
               db_pengguna.data[i].suhu_tubuh_max,
               db_pengguna.data[i].tekanan_darah_sistolik_min,
               db_pengguna.data[i].tekanan_darah_sistolik_max);
    }
    printf("---------------------------------------------------------------\n");
}

/* ************ Destruktor ************ */

/* Membebaskan memori yang dialokasikan untuk DatabasePenyakit */
void freeDatabasePenyakit(DatabasePenyakit *db_pengguna)
{
    free(db_pengguna->data);
    db_pengguna->data = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}