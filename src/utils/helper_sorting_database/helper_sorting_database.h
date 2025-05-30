/* File : helper_sorting_database.h */
/* Helper untuk sorting DatabasePengguna, DatabaseDokter, dan DatabasePasien berdasarkan ID */

#ifndef HELPER_SORTING_DATABASE_H
#define HELPER_SORTING_DATABASE_H

#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"

/* Mengurutkan DatabasePengguna berdasarkan ID pengguna secara ascending */
/* I.S. db_pengguna terdefinisi dan berisi data pengguna */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id */
void sortingDatabasePengguna(DatabasePengguna *db_pengguna);

/* Mengurutkan DatabaseDokter berdasarkan ID dokter secara ascending */
/* I.S. db_pengguna terdefinisi dan berisi data dokter */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id pada data dokter */
void sortingDatabaseDokter(DatabaseDokter *db_pengguna);

/* Mengurutkan DatabasePasien berdasarkan ID pasien secara ascending */
/* I.S. db_pengguna terdefinisi dan berisi data pasien */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id pada data pasien */
void sortingDatabasePasien(DatabasePasien *db_pengguna);

#endif
