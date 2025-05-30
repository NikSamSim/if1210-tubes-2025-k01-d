#ifndef ANTRIAN_PASIEN_H
#define ANTRIAN_PASIEN_H

#include <stdlib.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/matrix_Denah/matrix_Denah.h"

void daftarCheckup(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Melakukan pendaftaran check-up pasien dengan input data check-up dan memilih dokter yang tersedia.
   I.S.  current_user sudah login dengan status_login = true
   F.S.  Pasien terdaftar dalam antrian ruangan dokter atau antrian luar ruangan, status_checkup pasien menjadi 1. */

void antrianSaya(Denah denah_rs, DatabasePasien db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Menampilkan posisi pasien pada antrian check-up dokter yang sedang berjalan.
   I.S.  current_user sudah login dengan status_login = true
   F.S.  Menampilkan posisi antrian atau pesan jika pasien tidak terdaftar dalam antrian. */

void skipAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Memindahkan pasien ke posisi depan antrian luar ruangan dokter.
   I.S.  current_user sudah login dan pasien terdaftar dalam antrian luar ruangan
   F.S.  Posisi antrian pasien menjadi paling depan, atau pesan gagal jika tidak memungkinkan. */

void cancelAntrian(Denah *denah_rs, DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Membatalkan pendaftaran pasien dalam antrian luar ruangan dokter.
   I.S.  current_user sudah login dan pasien terdaftar dalam antrian luar ruangan
   F.S.  Pasien dihapus dari antrian, atau pesan gagal jika tidak terdaftar dalam antrian. */

#endif
