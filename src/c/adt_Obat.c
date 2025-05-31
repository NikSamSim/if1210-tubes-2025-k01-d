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
void createDatabaseObat(DatabaseObat *db_pengguna)
{
    db_pengguna->data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

/* ************ Getter ************ */

/* Mengembalikan Obat dengan id yang sesuai. Jika tidak ditemukan, mengembalikan Obat dengan nama "N/A" */
Obat getObatById(DatabaseObat *db_pengguna, int id)
{
    for (int i = 0; i < db_pengguna->jumlah; i++)
    {
        if (db_pengguna->data[i].id == id)
        {
            return db_pengguna->data[i];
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

/* Mencetak daftar obat yang tersimpan pada db_obat */
void printObat(DatabaseObat db_pengguna)
{
    printf("\n");
    printf("=========== DAFTAR OBAT ===========\n");
    printf("| %-5s | %-20s |\n", "ID", "Nama Obat");
    printf("------------------------------------\n");
    for (int i = 0; i < db_pengguna.jumlah; i++)
    {
        printf("| %-5d | %-4s |\n", db_pengguna.data[i].id, db_pengguna.data[i].nama);
    }
    printf("------------------------------------\n\n");
}

/* ************ Destruktor ************ */

/* Membebaskan memori dinamis yang digunakan oleh database obat */
/* I.S. database obat terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */
void freeDatabaseObat(DatabaseObat *db_pengguna)
{
    db_pengguna->data = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}