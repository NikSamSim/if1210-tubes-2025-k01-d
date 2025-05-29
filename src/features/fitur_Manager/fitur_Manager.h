/* File : pengguna.h */
/* Definisi fungsi-fungsi untuk operasi database pengguna, pasien, dan dokter */

#ifndef FITUR_MANAGER_H
#define FITUR_MANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "list_Inventory/list_Inventory.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"
#include "adt/stack_Obat/stack_Obat.h"
#include "adt/queue_Pasien/queue_Pasien.h"
#include "adt/matrix_Denah/matrix_Denah.h"
#include "adt/struct_Manager/struct_Manager.h"

/* *** Fungsi untuk melihat data pengguna *** */
void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* I.S. current_user sudah login dan akses terverifikasi */
/* F.S. Menampilkan daftar semua pengguna, tersortir berdasarkan pilihan pengguna */
/* Proses : Memvalidasi akses, menampilkan tabel pengguna dengan opsi sorting dan order */

/* *** Fungsi untuk melihat data pasien *** */
void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna current_user);
/* I.S. current_user sudah login dan merupakan manager */
/* F.S. Menampilkan daftar pasien, tersortir berdasarkan pilihan pengguna */
/* Proses : Memvalidasi akses manager, menampilkan daftar pasien dengan sorting sesuai pilihan */

/* *** Fungsi binary search pada pengguna berdasarkan ID *** */
int binarySearchIDUser(DatabasePengguna *db_pengguna, int lengthArr, int target);
/* I.S. Array pengguna sudah terurut berdasarkan ID */
/* F.S. Mengembalikan indeks pengguna dengan ID target, atau -1 jika tidak ditemukan */

/* *** Fungsi sorting pasien ascending berdasarkan username *** */
void sortingPenyakitAss(DatabasePasien *databaseSementara);
/* I.S. databaseSementara terisi pasien secara tidak terurut */
/* F.S. databaseSementara terurut ascending berdasarkan username pasien */

/* Mencari pasien berdasarkan input user */
void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user);
/* I.S. Database pasien dan pengguna saat ini sudah ada */
/* F.S. Menampilkan hasil pencarian pasien sesuai input user */

/* Mencari dokter berdasarkan input user */
void cariDokter(DatabaseDokter *db_dokter, Pengguna *current_user);
/* I.S. Database dokter dan pengguna saat ini sudah ada */
/* F.S. Menampilkan hasil pencarian dokter sesuai input user */

/* Menampilkan seluruh antrian pasien */
void lihatSeluruhAntrian(Denah d, DatabasePengguna db_pengguna, DatabasePasien db_pasien, Pengguna *current_user);
/* I.S. Denah, database pengguna, database pasien, dan pengguna saat ini sudah ada */
/* F.S. Menampilkan seluruh antrian pasien yang ada di rumah sakit */

/* Menugaskan dokter ke ruangan tertentu */
void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
/* I.S. Denah, database dokter, pengguna saat ini, dan status login sudah ada */
/* F.S. Dokter berhasil ditugaskan ke ruangan yang ditentukan */

/* Menambahkan dokter baru ke database */
void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
/* I.S. Database pengguna, database dokter, pengguna saat ini, dan status login sudah ada */
/* F.S. Dokter baru berhasil ditambahkan ke database */

#endif