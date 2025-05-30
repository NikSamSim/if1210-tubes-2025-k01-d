/* File : cari_data.h */
/* Berisi deklarasi fungsi pencarian data pengguna, pasien, dan dokter */

#ifndef CARI_DATA_H
#define CARI_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "utils/helper_sorting_database/helper_sorting_database.h"
#include "utils/helper_binary_search/helper_binary_search.h"

void cariUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Mencari pengguna berdasarkan ID atau Nama */
/* I.S. current_user sudah login dengan status_login = true dan role "manager" */
/* F.S. Menampilkan data pengguna yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian pengguna */

void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user);
/* Mencari pasien berdasarkan ID, Nama, atau Penyakit */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan data pasien yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian pasien */

void cariDokter(DatabaseDokter *db_dokter, Pengguna *current_user);
/* Mencari dokter berdasarkan ID atau Nama */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan data dokter yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian dokter */

#endif
