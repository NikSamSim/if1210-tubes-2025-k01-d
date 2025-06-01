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
/* I.S. database penyakit sudah terinisialisasi dan berisi data
   F.S. mengembalikan indeks penyakit dengan nama sesuai input,
        atau IDX_UNDEFF jika tidak ditemukan
*/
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
/* I.S. map penyakit-obat sudah terinisialisasi dan berisi data
   F.S. mengembalikan indeks entry penyakit dengan id == idx,
        atau IDX_UNDEFF jika tidak ditemukan
*/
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
/* I.S. map sudah terinisialisasi dan berisi data
   F.S. mengembalikan indeks entry penyakit dengan id_penyakit
        yang dicari,atau -1 jika tidak ditemukan
*/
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

/* ************ Destruktor ************ */

/* Membebaskan memori yang dialokasikan untuk DatabasePenyakit */
void freeDatabasePenyakit(DatabasePenyakit *db_pengguna)
{
    free(db_pengguna->data);
    db_pengguna->data = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}