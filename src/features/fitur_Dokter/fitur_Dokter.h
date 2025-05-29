/* File : fitur_Dokter.h */
/* Header fitur dokter untuk operasi dalam sistem rumah sakit */

#ifndef FITUR_DOKTER_H
#define FITUR_DOKTER_H

#include <dirent.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/struct_Manager/struct_Manager.h"

char *dokterDiRuangan(Denah *d, int row, int col);
/* I.S. denah sudah terinisialisasi, row dan col valid */
/* F.S. mengembalikan pointer username dokter di posisi (row, col) */

boolean isRuanganKosong(Denah *d, int row, int col);
/* I.S. denah sudah terinisialisasi, row dan col valid */
/* F.S. TRUE jika ruangan kosong (tidak ada dokter), FALSE jika ada dokter */

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username);
/* I.S. denah sudah terinisialisasi, row dan col valid, username valid */
/* F.S. TRUE jika ruangan ditempati dokter berbeda username, FALSE jika kosong atau sama */

void ngobatin(Pengguna *current_user, Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, MapObatPenyakit *m, boolean *status_login);
/* I.S. current_user login, status_login TRUE, semua database dan denah terinisialisasi */
/* F.S. pasien diobati jika memenuhi syarat, data inventori pasien diperbarui */

void diagnosisPasien(Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePasien *db_pasien, DatabasePenyakit *db_penggunaP, Pengguna *current_user, boolean *status_login);
/* I.S. current_user login, status_login TRUE, semua database dan denah terinisialisasi */
/* F.S. penyakit pasien didiagnosis dan riwayat diperbarui, pasien sembuh dikeluarkan dari antrean jika tidak ada penyakit */

#endif