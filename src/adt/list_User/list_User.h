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

/* ************ Operasi terhadap Database ************ */
void addNewUser(DatabasePengguna *db_pengguna, Pengguna pengguna_baru);
/* Menambahkan pengguna_baru ke database */
/* I.S. database pengguna terdefinisi */
/* F.S. pengguna_baru ditambahkan ke dalam database. Jika kapasitas penuh, diperbesar secara dinamis */

int searchUser(DatabasePengguna *db_pengguna, const char *username);
/* Mengirim indeks pengguna dengan username yang sesuai, atau -1 jika tidak ditemukan */

void deleteUser(DatabasePengguna *db_pengguna, int idx);
/* Menghapus pengguna pada indeks ke-idx dari database */
/* I.S. idx adalah indeks yang valid dalam database */
/* F.S. pengguna pada indeks idx dihapus dan elemen setelahnya digeser ke kiri */

void freeDatabasePengguna(DatabasePengguna *db_pengguna);
/* Membebaskan memori dinamis yang digunakan oleh database pengguna */
/* I.S. database pengguna terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */

#endif
