/* File: keluar.h */
/* Berisi deklarasi fungsi untuk proses keluar dari program utama,
   termasuk konfirmasi penyimpanan data dan pemanggilan fungsi penyimpanan bila diperlukan */

#ifndef KELUAR_H
#define KELUAR_H

#include <stdio.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/list_Obat/list_Obat.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"
#include "adt/matrix_Denah/matrix_Denah.h"
#include "file_Processing/file_Processing.h"
#include "adt/struct_Manager/struct_Manager.h"

/* *** Keluar Program *** */
void keluarProgram(Denah *d,
                   DatabasePengguna *db_pengguna,
                   DatabasePasien *db_pasien,
                   DatabaseDokter *db_dokter,
                   DatabasePenyakit *db_penyakit,
                   DatabaseObat *dob,
                   MapObatPenyakit *db_penggunaOP,
                   Manager *manager,
                   boolean *status);
/* Proses: Menanyakan kepada pengguna apakah ingin menyimpan data sebelum keluar dari program */
/* I.S. Semua data telah termuat di memori dan program siap untuk ditutup */
/* F.S. Jika pengguna memilih menyimpan (input 'y'), semua data disimpan ke file dan status di-set ke FALSE;
        Jika tidak (input 'n'), langsung keluar tanpa menyimpan, dan status juga di-set ke FALSE */

#endif
