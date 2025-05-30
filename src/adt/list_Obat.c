#include <stdio.h>
#include "list_Obat.h"

void createDatabaseObat(DatabaseObat *db_pengguna)
{
    db_pengguna->data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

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

void freeDatabaseObat(DatabaseObat *db_pengguna)
{
    db_pengguna->data = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}