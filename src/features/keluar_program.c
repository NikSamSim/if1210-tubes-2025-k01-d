#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

void keluarProgram(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *db_penggunaOP, Manager *manager, boolean *status)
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
        saveFiles(d, db_pengguna, db_pasien, db_dokter, db_penyakit, dob, db_penggunaOP, manager);
        *status = FALSE;
    }
    else
    {
        *status = FALSE;
    }
}