/* File : pasien_module.h */
/* Header untuk modul pasien dalam sistem rumah sakit */
/* Berisi deklarasi fungsi-fungsi operasi pasien seperti antrian, minum obat, dan check-up */

#ifndef FITUR_PASIEN_H
#define FITUR_PASIEN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/struct_Manager/struct_Manager.h"
#include "adt/matrix_Denah/matrix_Denah.h"

void printNyawa(int nyawa);
/* I.S. nyawa terdefinisi */
/* F.S. Menampilkan simbol sesuai jumlah nyawa */

void daftarCheckup(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* I.S. Denah, database pengguna, database pasien, dan user sedang login sudah terdefinisi */
/* F.S. Pasien masuk dalam antrian check-up */

void antrianSaya(Denah denah_rs, DatabasePasien db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
/* I.S. Denah rumah sakit, database pasien, dan user sedang login sudah terdefinisi */
/* F.S. Status antrian pasien ditampilkan di layar */

void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePengguna *db_pengguna, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* I.S. Denah, database obat, pengguna, penyakit, pasien, dan user sedang login sudah terdefinisi */
/* F.S. Status pasien diperbarui sesuai efek obat yang diminum */

void minumPenawar(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* I.S. Database pasien dan user sedang login sudah terdefinisi */
/* F.S. Efek obat pada pasien berkurang atau hilang */

void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *db_penyakit, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login);
/* I.S. Denah, database obat, penyakit, pasien, dan user sedang login sudah terdefinisi */
/* F.S. Pasien kembali ke keadaan pulang dan status diperbarui */

#endif // PASIEN_MODULE_H