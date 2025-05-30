/* File : list_user.h */
/* ADT Pengguna dan DatabasePengguna */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#ifndef LIST_USER_H
#define LIST_USER_H

#include "boolean.h"

#define MAX_CAPACITY 100
#define MAX_USER 100

/* *** Definisi Type *** */
typedef struct
{
    int id;
    char username[50];
    char password[50];
    char role[10]; /* "pasien", "dokter", atau "manager" */
} Pengguna;

typedef struct
{
    Pengguna *pengguna; /* Array dinamis penyimpan data pengguna */
    int jumlah;         /* Banyaknya data pengguna */
    int kapasitas;      /* Kapasitas array pengguna */
} DatabasePengguna;

/* ************ Konstruktor ************ */
void createDatabaseUser(DatabasePengguna *db_pengguna);
/* I.S. sembarang */
/* F.S. Terbentuk database pengguna kosong dengan kapasitas awal MAX_CAPACITY */

/* ************ Predikat ************ */
boolean isDatabaseUserEmpty(DatabasePengguna *db_pengguna);
/* Mengirim true jika database pengguna kosong */

/* ************ Operasi Add/Delete ************ */
void addNewUser(DatabasePengguna *db_pengguna, Pengguna pengguna_baru);
/* Menambahkan pengguna_baru ke database */
/* I.S. database pengguna terdefinisi */
/* F.S. pengguna_baru ditambahkan ke dalam database. Jika kapasitas penuh, diperbesar secara dinamis */

void deleteUser(DatabasePengguna *db_pengguna, int idx);
/* Menghapus pengguna pada indeks ke-idx dari database */
/* I.S. idx adalah indeks yang valid dalam database */
/* F.S. pengguna pada indeks idx dihapus dan elemen setelahnya digeser ke kiri */

/* *** Getter *** */
int lastIdxUser(DatabasePengguna *db_pengguna);
/* Mengembalikan ID terbesar dari pengguna dalam database */
/* I.S. db_pengguna terdefinisi dan dapat kosong */
/* F.S. Mengembalikan ID terbesar jika database tidak kosong,
       atau -1 jika database kosong */

/* *** Operasi Searching *** */
int searchUser(DatabasePengguna *db_pengguna, const char *username);
/* Mengirim indeks pengguna dengan username yang sesuai, atau -1 jika tidak ditemukan */

void swapUser(Pengguna *a, Pengguna *b);
/* Menukar nilai antara pointer a dan b */
/* I.S. a dan b menunjuk ke data pengguna yang valid */
/* F.S. Nilai a dan b bertukar tempat */

/* *** Operasi Sorting *** */
void sortUser(Pengguna arr[], int n, int mode, int ascending);
/* Mengurutkan array of Pengguna berdasarkan ID atau username dengan metode bubble sort */
/* I.S. arr terdefinisi berisi n elemen pengguna */
/*      mode = 1 untuk pengurutan berdasarkan ID
         mode ≠ 1 untuk pengurutan berdasarkan username (lexicographically)
         ascending = 1 untuk urutan naik, 0 untuk urutan turun */
/* F.S. Array arr terurut sesuai mode dan arah pengurutan */

/* *** Operasi Salin *** */
void copyDatabasePengguna(const DatabasePengguna *asal, DatabasePengguna *tujuan);
/* Proses : Menyalin seluruh isi database pengguna dari 'asal' ke 'tujuan' */
/* I.S. 'asal' terdefinisi, 'tujuan' bisa kosong */
/* F.S. 'tujuan' menjadi salinan identik dari 'asal', termasuk jumlah dan isi pengguna */

/* *** Dealokasi *** */
void freeDatabasePengguna(DatabasePengguna *db_pengguna);
/* Membebaskan memori dinamis yang digunakan oleh database pengguna */
/* I.S. database pengguna terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */

#endif
