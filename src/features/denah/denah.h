/* File: denah.h */
/* Berisi deklarasi fungsi untuk menampilkan denah ruangan rumah sakit Nimons
   serta detail isi ruangan termasuk dokter dan pasien yang sedang menempatinya */

#ifndef DENAH_H
#define DENAH_H

#include <stdio.h>
#include <stdlib.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/matrix_Denah/matrix_Denah.h"

/* *** Lihat Denah *** */
void lihatDenah(Denah d, boolean *status_login);
/* Menampilkan denah rumah sakit dalam bentuk grid berdasarkan ukuran denah */
/* I.S. status_login TRUE/FALSE */
/* F.S. Jika TRUE, menampilkan layout ruangan dengan kode ruangan (contoh: A1, B2, dst)
        Jika FALSE, menampilkan peringatan untuk login terlebih dahulu */

/* *** Lihat Detail Ruangan *** */
void lihatDetailRuangan(Denah d, DatabasePengguna db_pengguna, boolean *status_login);
/* Menampilkan detail informasi ruangan tertentu berdasarkan input kode ruangan */
/* I.S. status_login TRUE/FALSE, user memasukkan kode ruangan seperti A1 atau C3 */
/* F.S. Jika TRUE, tampilkan dokter dan daftar pasien pada ruangan tersebut
        Jika FALSE, tampilkan peringatan login terlebih dahulu */

#endif