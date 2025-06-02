/* File : adt_User.h */
/* ADT Pengguna dan DatabasePengguna */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. Terbentuk database pengguna kosong dengan kapasitas awal MAX_CAPACITY */
void createDatabaseUser(DatabasePengguna *db_pengguna)
{
    db_pengguna->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

/* ************ Predikat ************ */

/* Mengirim true jika database pengguna kosong */
boolean isDatabaseUserEmpty(DatabasePengguna *db_pengguna)
{
    return db_pengguna->jumlah == 0;
}

/* *** Getter *** */

/* Mengembalikan ID pengguna terbesar di database */
/* I.S. db_pengguna terdefinisi sebagai pointer ke sebuah
       DatabasePengguna.
   F.S. Mengembalikan ID pengguna terbesar (terakhir) yang ada
        di dalam database. Jika database kosong, mengembalikan
        0.
*/
int lastIdxUser(DatabasePengguna *db_pengguna)
{
    if (isDatabaseUserEmpty(db_pengguna))
    {
        return 0;
    }
    else
    {
        int max = db_pengguna->pengguna[0].id;
        for (int i = 1; i < db_pengguna->jumlah; i++)
        {
            if (max < db_pengguna->pengguna[i].id)
            {
                max = db_pengguna->pengguna[i].id;
            }
        }
        return max;
    }
}

/* ************ Operasi Add/Delete ************ */

/* Menambahkan pengguna_baru ke database */
/* I.S. database pengguna terdefinisi */
/* F.S. pengguna_baru ditambahkan ke dalam database. Jika kapasitas penuh, diperbesar secara dinamis */
void addNewUser(DatabasePengguna *db_pengguna, Pengguna pengguna_baru)
{
    if (db_pengguna->jumlah >= db_pengguna->kapasitas)
    {
        db_pengguna->kapasitas *= 2;
        Pengguna *slot_baru = realloc(db_pengguna->pengguna, sizeof(Pengguna) * db_pengguna->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_pengguna->pengguna = slot_baru;
    }
    db_pengguna->pengguna[db_pengguna->jumlah++] = pengguna_baru;
}

/* Menghapus pengguna pada indeks ke-idx dari database */
/* I.S. idx adalah indeks yang valid dalam database */
/* F.S. pengguna pada indeks idx dihapus dan elemen setelahnya digeser ke kiri */
void deleteUser(DatabasePengguna *db_pengguna, int idx)
{
    for (int i = idx; i < db_pengguna->jumlah - 1; i++)
    {
        db_pengguna->pengguna[i] = db_pengguna->pengguna[i + 1];
    }
    db_pengguna->jumlah--;
}

/* *** Operasi Searching *** */

/* Mengirim indeks pengguna dengan username yang sesuai
   I.S. db_pengguna sudah terinisialisasi dan berisi data
       pengguna
   F.S. mengembalikan indeks pengguna dengan username sesuai
        input, atau -1 jika tidak ditemukan
*/
int searchUserByUsername(DatabasePengguna *db_pengguna, const char *username)
{
    for (int i = 0; i < db_pengguna->jumlah; i++)
    {
        if (strcmp(db_pengguna->pengguna[i].username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* *** Destruktor *** */

/* Membebaskan memori dinamis yang digunakan oleh database pengguna */
/* I.S. database pengguna terdefinisi */
/* F.S. memori dinamis dibebaskan dan pointer diset ke NULL */
void freeDatabasePengguna(DatabasePengguna *db_pengguna)
{
    free(db_pengguna->pengguna);
    db_pengguna->pengguna = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}