/**
 * @file file_Processing.c
 * @brief Modul untuk membaca dan menyimpan data sistem rumah sakit Nimons dari/ke file.
 *
 * Modul ini mencakup fungsi-fungsi untuk:
 * - Mengecek keberadaan folder dan membuat folder baru
 * - Memuat dan menyimpan data pengguna (pasien, dokter, manajer)
 * - Memuat dan menyimpan data obat
 * - Memuat dan menyimpan data penyakit
 * - Memuat dan menyimpan konfigurasi sistem
 *
 * Data dibaca dari file CSV dan TXT dalam folder yang ditentukan dan disimpan kembali dalam format serupa.
 *
 */

#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H

#include "adt/matrix_Denah/matrix_Denah.h"
#include "adt/struct_Manager/struct_Manager.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "list_Inventory/list_Inventory.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"
#include "adt/stack_Obat/stack_Obat.h"
#include "adt/queue_Pasien/queue_Pasien.h"

int doesFolderExist(const char *nama_folder);
/* Mengecek apakah folder dengan nama `nama_folder` ada di direktori saat ini */
/* Mengembalikan 1 jika folder ada, 0 jika tidak */

void makeFolder(const char *nama_folder);
/* Membuat folder baru dengan nama `nama_folder` jika belum ada */
/* I.S. Folder dengan nama `nama_folder` mungkin belum ada */
/* F.S. Folder dengan nama `nama_folder` dibuat di direktori saat ini */

/* *** PEMROSESAN SELURUH FILE *** */

void loadFiles(char *nama_folder_buka, Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabaseObat *dob, DatabasePenyakit *db_penyakit, MapObatPenyakit *m, Manager *manager);
/* Membaca semua data dari folder `nama_folder_buka` dan memuatnya ke struktur data program */
/* I.S. Struktur data mungkin kosong */
/* F.S. Semua data dari file dimuat ke dalam Denah, database pengguna, pasien, dokter, obat, penyakit, map obat-penyakit, dan manager */

void saveFiles(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, DatabasePenyakit *db_penyakit, DatabaseObat *dob, MapObatPenyakit *db_penggunaOP, Manager *manager);
/* Menyimpan seluruh data dari program ke dalam folder hasil penyimpanan */
/* I.S. Struktur data terisi oleh data program */
/* F.S. Data disimpan ke file-file sesuai format dalam folder tertentu */

/* *** PEMROSESAN FILE USER *** */

void loadUser(char *nama_folder_buka, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Manager *manager);
/* Membaca data pengguna (admin, pasien, dokter) dari folder `nama_folder_buka` */
/* I.S. Database pengguna, pasien, dokter, dan manager mungkin kosong */
/* F.S. File pengguna dibaca dan diisi ke masing-masing database */

void saveUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, const char *nama_folder_tutup);
/* Menyimpan data pengguna (admin, pasien, dokter) ke folder `nama_folder_tutup` */
/* I.S. Database pengguna dan pasien telah terisi */
/* F.S. File pengguna ditulis di folder tujuan penyimpanan */

/* *** PEMROSESAN FILE OBAT *** */

void loadObat(const char *folder_name, DatabaseObat *db_pengguna);
/* Membaca data obat dari file di folder `folder_name` dan memuatnya ke dalam database obat */
/* I.S. Database obat mungkin kosong */
/* F.S. Database obat terisi sesuai isi file */

void saveObat(DatabaseObat *dob, const char *nama_folder_tutup);
/* Menyimpan data obat ke dalam file di folder `nama_folder_tutup` */
/* I.S. Database obat telah terisi */
/* F.S. Data obat tersimpan ke file dalam folder tujuan */

/* *** PEMROSESAN FILE PENYAKIT *** */

void loadPenyakit(const char *folder_name, DatabasePenyakit *db_pengguna);
/* Membaca data penyakit dari file di folder `folder_name` dan memuatnya ke dalam database penyakit */
/* I.S. Database penyakit mungkin kosong */
/* F.S. Database penyakit terisi sesuai isi file */

void savePenyakit(DatabasePenyakit *dbPenyakit, const char *filename);
/* I.S. DatabasePenyakit terdefinisi dan berisi data penyakit */
/* F.S. File .csv berisi representasi data dari DatabasePenyakit tersimpan */
/* Proses: Menulis seluruh isi DatabasePenyakit ke dalam file eksternal .csv */

/* *** PEMROSESAN FILE RELASI OBAT-PENYAKIT *** */

void loadObatPenyakit(DatabasePenyakit *dbPenyakit, const char *filename);
/* I.S. file .csv berisi data relasi obat-penyakit tersedia dan valid */
/* F.S. Relasi antara penyakit dan obat dalam DatabasePenyakit terisi */
/* Proses: Membaca file eksternal .csv dan menghubungkan obat dengan penyakit sesuai file */

void saveObatPenyakit(DatabasePenyakit *dbPenyakit, const char *filename);
/* I.S. DatabasePenyakit berisi relasi antara obat dan penyakit */
/* F.S. File .csv berisi representasi relasi tersebut tersimpan */
/* Proses: Menulis semua relasi penyakit-obat dari DatabasePenyakit ke dalam file eksternal */

/* *** PEMROSESAN FILE KONFIGURASI RUMAH SAKIT *** */

void loadConfig(Denah *denah, const char *filename);
/* I.S. file config.txt tersedia dan berisi konfigurasi denah rumah sakit */
/* F.S. Denah terisi sesuai dengan informasi dari file */
/* Proses: Membaca file config.txt dan mengisi struktur Denah berdasarkan isi file */

void saveConfig(Denah *denah, const char *filename);
/* I.S. Struktur Denah terdefinisi dan berisi informasi konfigurasi */
/* F.S. File config.txt berisi representasi konfigurasi dari Denah */
/* Proses: Menulis informasi dari Denah ke dalam file config.txt */

#endif
