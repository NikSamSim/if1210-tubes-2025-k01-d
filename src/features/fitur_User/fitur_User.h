/* File : myheader.h */
/* Definisi dan prototipe fungsi untuk sistem antrian, pengguna, dan penghitungan */
/* Menggunakan tipe data Queue dengan alokasi statik dan representasi array */
/* Juga mencakup fungsi login, logout, register, dan hitung entitas dalam database */

#ifndef FITUR_USER_H
#define FITUR_USER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define IDX_UNDEF -1
#define MAX_QUEUE 100
#define MAX_USER 50

#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "adt/struct_Manager/struct_Manager.h"

/* *** Kreator *** */
/* Membuat antrian kosong */
void CreateQueue(Queue *q);
/* I.S. sembarang */
/* F.S. q kosong terbentuk dengan indeks head dan tail bernilai IDX_UNDEF */

/* *** Fungsi Login *** */
/* Melakukan proses login pengguna */
/* I.S. Database pengguna terdefinisi, status login belum diketahui */
/* F.S. Jika berhasil, status_login bernilai true dan current_user terisi */
/*       Jika gagal, status_login tetap false */
void loginPengguna(DatabasePengguna *db_pengguna, boolean *status_login, Pengguna *current_user);

/* *** Fungsi Logout *** */
/* Melakukan proses logout pengguna */
/* I.S. status_login bernilai true */
/* F.S. status_login bernilai false dan current_user di-reset */
void logout(boolean *status_login, Pengguna *current_user);

/* *** Fungsi Register *** */
/* Mendaftarkan pengguna baru sebagai pasien */
/* I.S. Database pengguna dan pasien tersedia */
/* F.S. Pasien baru terdaftar dan ditambahkan ke database */
void registerPasien(DatabasePengguna *db_pengguna, boolean *status_login);

/* *** Fungsi Hitung *** */
/* Menghitung jumlah manager dalam data manager */
/* I.S. manager sudah terdefinisi */
/* F.S. Mengembalikan jumlah manager */
int hitungManager(DatabasePengguna *db_pengguna);

/* Menghitung jumlah dokter dalam database dokter */
/* I.S. db_pengguna_dokter sudah terdefinisi */
/* F.S. Mengembalikan jumlah dokter */
int hitungDokter(DatabasePengguna *db_pengguna);

/* Menghitung jumlah pasien dalam database pasien */
/* I.S. db_pengguna_pasien sudah terdefinisi */
/* F.S. Mengembalikan jumlah pasien */
int hitungPasien(DatabasePengguna *db_pengguna);

#endif