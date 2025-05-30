/* File : doctor_management.h */
/* Berisi deklarasi fungsi manajemen dokter seperti menambah dan menugaskan dokter ke ruangan */

#ifndef DOCTOR_MANAGEMENT_H
#define DOCTOR_MANAGEMENT_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/matrix_Denah/matrix_Denah.h"
#include "adt/struct_Manager/struct_Manager.h"
#include "utils/general_helper/general_helper.c"

/* *** Menambahkan Dokter Baru *** */
void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
/* Proses : Menambahkan dokter baru ke database pengguna dan database dokter */
/* I.S. :
   - current_user adalah pengguna dengan role "manager" yang sudah login (status_login = true)
   - Database pengguna dan dokter telah terdefinisi
*/
/* F.S. :
   - Jika username belum digunakan, pengguna baru dengan role "dokter" ditambahkan ke database
   - Jika username sudah ada, muncul pesan kesalahan dan tidak dilakukan perubahan
*/

/* *** Menugaskan Dokter ke Ruangan *** */
void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login);
/* Proses : Menugaskan dokter ke ruangan tertentu dalam denah rumah sakit */
/* I.S. :
   - current_user adalah pengguna dengan role "manager" yang sudah login (status_login = true)
   - Denah dan database dokter telah terdefinisi
   - Ruangan input diberikan dalam format string (misal: A3)
*/
/* F.S. :
   - Jika valid: dokter ditugaskan ke ruangan tersebut
   - Jika tidak valid atau ruangan sudah ditempati: muncul pesan kesalahan, tidak ada perubahan yang dilakukan
*/

#endif