/* File : adt_Obat.c */
/* ADT Obat dan DatabaseObat */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. Terbentuk database obat kosong dengan kapasitas awal MAX_CAPACITY */
void createDatabaseObat(DatabaseObat *db_obat)
{
    db_obat->data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
    db_obat->jumlah = 0;
    db_obat->kapasitas = MAX_CAPACITY;
}

/* ************ Operasi Add ************ */

/* Menambahkan obat baru ke database */
/* I.S.  db_obat terdefinisi dan mungkin penuh, data obat belum ada */
/* F.S.  Jika belum penuh, data obat baru ditambahkan ke database */
void addObat(DatabaseObat *db_obat, Obat obat)
{
    if (db_obat->jumlah >= db_obat->kapasitas)
    {
        db_obat->kapasitas *= 2;
        Obat *slot_baru = realloc(db_obat->data, sizeof(Obat) * db_obat->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_obat->data = slot_baru;
    }
    db_obat->data[db_obat->jumlah++] = obat;
}

/* ************ Getter ************ */

/* Mengembalikan Obat dengan id yang sesuai. Jika tidak ditemukan, mengembalikan Obat dengan nama "N/A" */
Obat getObatById(DatabaseObat *db_obat, int id)
{
    for (int i = 0; i < db_obat->jumlah; i++)
    {
        if (db_obat->data[i].id == id)
        {
            return db_obat->data[i];
        }
    }
    // Jika tidak ditemukan, kembalikan nama "N/A"
    Obat kosong = {id, "N/A"};
    return kosong;
}

/* ************ Skema Searching ************ */

/* Mengirim indeks obat dengan id_obat yang sesuai, atau IDX_UNDEFF jika tidak ditemukan */
int searchObat(DatabaseObat *db_obat, int id_obat)
{
    for (int i = 0; i < db_obat->jumlah; i++)
    {
        if (db_obat->data[i].id == id_obat)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* ************ Destruktor ************ */

/* Membebaskan memori dinamis yang digunakan oleh database obat */
/* I.S. database obat terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */
void freeDatabaseObat(DatabaseObat *db_obat)
{
    free(db_obat->data);
    db_obat->data = NULL;
    db_obat->jumlah = 0;
    db_obat->kapasitas = 0;
}