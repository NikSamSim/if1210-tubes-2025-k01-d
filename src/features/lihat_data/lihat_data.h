/* File : print_data.h */
/* Berisi deklarasi fungsi untuk menampilkan data pengguna, pasien, dokter, dan seluruh antrian */

#ifndef LIHAT_DATA_H
#define LIHAT_DATA_H

#include <stdio.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"

/* Menampilkan semua pengguna di database */
void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Menampilkan data pengguna yang ada di database */
/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
/* I.S. current_user sudah login dengan status_login = true */
/*      current_user memiliki role "manager" */
/* F.S. Menampilkan seluruh pengguna yang tersimpan, termasuk ID, Nama, Role, dan Riwayat Penyakit (jika role = pasien) */

/* Menampilkan semua pengguna dengan role pasien */
void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna current_user);
/* Proses : Menampilkan data pasien yang ada di database */
/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan ID, Nama, dan Riwayat Penyakit untuk semua pasien */

/* Menampilkan semua dokter di database */
void lihatDokter(DatabaseDokter *db_dokter, Pengguna current_user);
/* Proses : Menampilkan data dokter yang ada di database */
/*          Data dapat diurutkan berdasarkan ID, Nama, atau Aura secara ASC atau DESC */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan ID, Nama, dan Aura setiap dokter */

/* Menampilkan seluruh antrian pasien di setiap ruangan */
void lihatSeluruhAntrian(Denah d, DatabasePengguna db_pengguna, DatabasePasien db_pasien, Pengguna *current_user);
/* Proses : Menampilkan data antrian pasien pada setiap ruangan yang ada */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan isi dan antrian semua ruangan, termasuk nama dokter dan pasien yang berada di dalam/antri */

#endif
