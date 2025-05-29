/* File : list_obat.h */
/* ADT Obat dan DatabaseObat */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#ifndef LIST_OBAT_H
#define LIST_OBAT_H

#define MAX_CAPACITY 100
#define IDX_UNDEFF -1

#include "boolean.h"

/* *** Definisi Type Obat *** */
typedef struct
{
    int id;
    char nama[50];
} Obat;

typedef struct
{
    Obat *data;    /* Array dinamis penyimpan data obat */
    int jumlah;    /* Banyaknya data obat */
    int kapasitas; /* Kapasitas array obat */
} DatabaseObat;

/* ************ Konstruktor ************ */
void createDatabaseObat(DatabaseObat *db_obat);
/* I.S. sembarang */
/* F.S. Terbentuk database obat kosong dengan kapasitas awal MAX_CAPACITY */

/* ************ Getter ************ */
Obat getObatById(DatabaseObat *db_obat, int id);
/* Mengembalikan Obat dengan id yang sesuai. Jika tidak ditemukan, mengembalikan Obat dengan nama "N/A" */

/* ************ Operasi terhadap Database ************ */
int searchObat(DatabaseObat *db_obat, int id_obat);
/* Mengirim indeks obat dengan id_obat yang sesuai, atau IDX_UNDEFF jika tidak ditemukan */

void printObat(DatabaseObat db_obat);
/* Mencetak daftar obat yang tersimpan pada db_obat */

void freeDatabaseObat(DatabaseObat *db_obat);
/* Membebaskan memori dinamis yang digunakan oleh database obat */
/* I.S. database obat terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */

#endif