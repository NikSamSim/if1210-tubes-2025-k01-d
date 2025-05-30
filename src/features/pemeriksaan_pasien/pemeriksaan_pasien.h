/* File : pemeriksaan_pasien.h */
/* Definisi fungsi pemeriksaan pasien: pendaftaran check-up & diagnosis pasien */

#ifndef PEMERIKSAAN_PASIEN_H
#define PEMERIKSAAN_PASIEN_H

#include <stdio.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/list_Obat/list_Obat.h"
#include "adt/queue_Pasien/queue_Pasien.h"
#include "utils/helper/helper.h"

/* *** Pendaftaran Check-Up *** */
void daftarCheckup(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* Proses : Mendaftarkan pasien (yang sedang login) ke dalam antrian check-up sesuai ruangan dokter pada denah */
/* I.S. :
   - current_user adalah pasien yang sedang login
   - status_login = true
   - Database pengguna, pasien, dan denah telah dimuat dengan benar
   - Pasien belum berada dalam antrian check-up
*/
/* F.S. :
   - Jika pasien belum terdaftar: ID pasien dimasukkan ke antrian ruangan yang sesuai pada denah
   - Jika pasien sudah terdaftar: tidak terjadi perubahan, hanya menampilkan pesan
*/

/* *** Diagnosis Pasien oleh Dokter *** */
void diagnosisPasien(Denah *denah_rs, DatabaseDokter *db_dokter, DatabasePasien *db_pasien, DatabasePenyakit *db_penggunaP, Pengguna *current_user, boolean *status_login);
/* Proses : Dokter memanggil pasien dari antrian dan menentukan diagnosis berdasarkan gejala pasien */
/* I.S. :
   - current_user adalah dokter yang sedang login
   - status_login = true
   - Database dokter, pasien, penyakit, dan denah telah dimuat dengan benar
   - Antrian pasien mungkin kosong atau berisi
*/
/* F.S. :
   - Jika antrian tidak kosong:
       - Pasien terdepan di antrian diproses
       - Sistem mencocokkan gejala dengan database penyakit
       - Diagnosis disimpan dalam data pasien
   - Jika antrian kosong: tidak ada perubahan, hanya menampilkan pesan
*/

#endif