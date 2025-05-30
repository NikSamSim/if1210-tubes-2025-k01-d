/* File : general_helper.h */
/* Berisi deklarasi fungsi-fungsi helper umum seperti validasi, parsing CSV, case insensitive checking, dan utilities lain */

#ifndef GENERAL_HELPER_H
#define GENERAL_HELPER_H

#include <stdio.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"

/* Membersihkan input buffer dari karakter '\n' atau EOF */
/* I.S. buffer input mungkin mengandung karakter '\n' atau sisa input */
/* F.S. buffer input dibersihkan hingga mencapai newline atau EOF */
/* Proses: Membaca dan membuang karakter hingga '\n' atau EOF */
void clearInputBuffer(void);

/* Validasi akses berdasarkan role pengguna */
/* I.S. current_user sudah terdefinisi, status_login dan role diberikan */
/* F.S. Jika belum login atau role tidak cocok, menampilkan pesan dan mengembalikan kontrol */
/* Proses: Membandingkan status login dan role dengan yang diharapkan */
void validasiAkses(Pengguna *current_user, boolean *status_login, const char *role);

/* Parsing field CSV dari file dengan delimiter tertentu */
/* I.S. fp pada posisi awal field, delimiter dan dest terdefinisi */
/* F.S. dest berisi string hasil baca hingga delimiter, newline, atau EOF */
/* Proses: Membaca karakter hingga delimiter atau newline */
void parseCSVField(char *dest, FILE *fp, char delimiter);

/* Mengubah seluruh karakter string ke lowercase */
/* I.S. s adalah string dengan campuran huruf besar dan kecil */
/* F.S. s berisi string dengan semua huruf kecil */
/* Proses: Melakukan iterasi karakter dan mengubah huruf kapital menjadi kecil */
void toLower(char *s);

/* Mencari index pengguna berdasarkan username (case insensitive) */
/* I.S. db_pengguna terdefinisi dan username diberikan */
/* F.S. Mengembalikan indeks pengguna jika ditemukan, -1 jika tidak */
/* Proses: Membandingkan username dalam database dengan username input tanpa case sensitivity */
int caseInsensitiveChecker(DatabasePengguna **db_pengguna, const char *username);

/* Membandingkan dua string nama dengan memperhatikan angka di dalamnya */
/* I.S. a dan b adalah string nama */
/* F.S. Mengembalikan nilai perbandingan secara lexikografis dan numerik */
/* Proses: Membandingkan karakter per karakter, menganggap angka sebagai nilai numerik */
int bandingkanNama(const char *a, const char *b);

/* Menampilkan deskripsi sorting berdasarkan mode dan order */
/* I.S. mode dan order diberikan, tipe string menjelaskan tipe data yang disort */
/* F.S. Menampilkan informasi proses sorting ke stdout */
/* Proses: Menampilkan mode sorting (ID/nama) dan urutan (ascending/descending) */
void deskripsiSort(int mode, int order, const char *tipe);

#endif