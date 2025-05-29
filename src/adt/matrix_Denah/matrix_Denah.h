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

#endif
