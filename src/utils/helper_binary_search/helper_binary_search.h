/* File : helper_binary_search.h */
/* Berisi deklarasi fungsi binary search untuk mencari ID pengguna, pasien, dan dokter */

#ifndef HELPER_BINARY_SEARCH_H
#define HELPER_BINARY_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"

int binarySearchIDUser(DatabasePengguna *db_pengguna, int lengthArr, int target);
/* Mencari index pengguna berdasarkan ID dengan binary search */
/* I.S. db_pengguna terurut berdasarkan ID, lengthArr adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index pengguna jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array pengguna berdasarkan ID */

int binarySearchIDPasien(DatabasePasien *db_pasien, int lengthArr, int target);
/* Mencari index pasien berdasarkan ID dengan binary search */
/* I.S. db_pasien terurut berdasarkan ID, lengthArr adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index pasien jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array pasien berdasarkan ID */

int binarySearchDokter(DatabaseDokter *db_dokter, int lengthArr, int target);
/* Mencari index dokter berdasarkan ID dengan binary search */
/* I.S. db_dokter terurut berdasarkan ID, lengthArr adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index dokter jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array dokter berdasarkan ID */

#endif