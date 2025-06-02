/* File: exit.c */
/* Berisi fungsi untuk proses keluar dari program utama,
   termasuk konfirmasi penyimpanan data dan pemanggilan fungsi penyimpanan bila diperlukan */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* *** Keluar Program *** */

/* I.S. Semua data telah termuat di memori dan program siap untuk ditutup */
/* F.S. Jika pengguna memilih menyimpan (input 'y'), semua data disimpan ke file dan status di-set ke FALSE;
        Jika tidak (input 'n'), langsung keluar tanpa menyimpan, dan status juga di-set ke FALSE */
/* Proses: Menanyakan kepada pengguna apakah ingin menyimpan data sebelum keluar dari program */
void keluarProgram(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *db_obat, MapObatPenyakit *map_obat_penyakit, Manager *manager, boolean *status)
{
    char simpanFile;
    while (TRUE)
    {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        scanf(" %c", &simpanFile);
        if (simpanFile == 'y' || simpanFile == 'n')
            break;
    }
    if (simpanFile == 'y')
    {
        saveFiles(d, db_pengguna, db_pasien, db_dokter, db_penyakit, db_obat, map_obat_penyakit, manager);
        *status = FALSE;
    }
    else
    {
        *status = FALSE;
    }
}