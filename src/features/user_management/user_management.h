/* File: user_management.h */
/* Berisi deklarasi fungsi untuk manajemen pengguna: login, registrasi, logout,
   serta tampilan bantuan sesuai role pengguna dalam sistem rumah sakit Nimons */

#ifndef USER_MANAGEMENT_H
#define USER_MANAGEMENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/stack_Obat/stack_Obat.h"
#include "adt/list_Obat/list_Obat.h"
#include "adt/matrix_Denah/matrix_Denah.h"
#include "adt/linkedlist_Int/linkedlist_Int.h"
#include "adt/struct_Manager/struct_Manager.h"
#include "file_Processing/file_Processing.h"

/* *** LOGIN / LOGOUT / REGISTER *** */
void loginPengguna(DatabasePengguna *db_pengguna, boolean *status_login, Pengguna *current_user);
/* Proses: Menerima input username dan password, lalu mencocokkan dengan data pengguna dalam database */
/* I.S. Belum login */
/* F.S. Jika valid, current_user terisi data pengguna, status_login menjadi TRUE */

void logout(boolean *status_login, Pengguna *current_user);
/* Proses: Logout dari sistem dengan menghapus data current_user */
/* I.S. Sudah login */
/* F.S. current_user kosong, status_login menjadi FALSE */

void registerPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, boolean *status_login);
/* Proses: Mendaftarkan pengguna baru dengan role "pasien" ke dalam database */
/* I.S. Belum login */
/* F.S. Database pengguna dan pasien bertambah satu elemen baru jika username unik */

void lupaPassword(DatabasePengguna *db_pengguna, boolean *status_pengguna);
/* Proses: Mengganti password pengguna jika kode unik (RLE dari username) cocok */
/* I.S. Sudah login */
/* F.S. Password pengguna berhasil diperbarui jika valid */

/* *** INFORMASI AKUN *** */
void lihatAkun(DatabasePengguna *db_pengguna_pengguna, DatabasePasien *db_pengguna_pasien, Pengguna *current_user, boolean *status_login);
/* Proses: Menampilkan informasi akun dari pengguna yang sedang login */
/* I.S. Bisa belum atau sudah login */
/* F.S. Informasi akun tampil di layar jika sedang login */

/* *** HELP DAN INFORMASI ROLE *** */
void help(Pengguna *current_user, Manager *manger, DatabaseDokter *db_pengguna_dokter, DatabasePasien *db_pengguna_pasien);
/* Proses: Menampilkan bantuan (help) sesuai dengan role pengguna yang sedang login */
/* I.S. current_user terisi */
/* F.S. Informasi bantuan tampil di layar */

void helpGuest();
/* Proses: Menampilkan menu bantuan untuk pengguna yang belum login */
/* I.S. Tidak login */
/* F.S. Informasi bantuan untuk guest tampil */

void helpFootnote();
/* Proses: Menampilkan catatan kaki tambahan pada menu bantuan */
/* I.S. Sembarang */
/* F.S. Footnote tampil di layar */

void helpManager(char *username, Manager *mgr, DatabaseDokter *db_dokter, DatabasePasien *db_pasien);
/* Proses: Menampilkan menu bantuan untuk pengguna dengan role manager */
/* I.S. Username dan database pengguna terdefinisi */
/* F.S. Informasi bantuan tampil di layar */

void helpDokter(char *username);
/* Proses: Menampilkan menu bantuan untuk pengguna dengan role dokter */
/* I.S. Username terdefinisi */
/* F.S. Informasi bantuan tampil di layar */

void helpPasien(char *username);
/* Proses: Menampilkan menu bantuan untuk pengguna dengan role pasien */
/* I.S. Username terdefinisi */
/* F.S. Informasi bantuan tampil di layar */

/* *** STATISTIK PENGGUNA *** */
int hitungManager(Manager *manager);
/* Mengembalikan 1 jika terdapat data manager, 0 jika tidak */

int hitungDokter(DatabaseDokter *db_pengguna_dokter);
/* Mengembalikan jumlah total dokter dalam database */

int hitungPasien(DatabasePasien *db_pengguna_pasien);
/* Mengembalikan jumlah total pasien dalam database */

#endif