#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

void createDatabaseObat(DatabaseObat *db)
{
    db->data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
}

void loadObat(const char *folder_name, DatabaseObat *db)
{
    char filename[100];
    sprintf(filename, "%s/obat.csv", folder_name);
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    int baris = 0;

    while (fgets(line, sizeof(line), file))
    {
        if (baris == 0)
        {
            baris++;
            continue;
        } // skip header

        int i = 0, pos = 0, field = 0;
        char temp[128] = {0};
        Obat o = {0};

        while (1)
        {
            char c = line[i];

            if (c == ';' || c == '\n' || c == '\0')
            {
                temp[pos] = '\0';
                switch (field)
                {
                case 0:
                    o.id = atoi(temp);
                    break;
                case 1:
                    strncpy(o.nama, temp, sizeof(o.nama) - 1);
                    o.nama[sizeof(o.nama) - 1] = '\0';
                    break;
                }
                field++;
                pos = 0;
                memset(temp, 0, sizeof(temp));

                if (c == '\n' || c == '\0')
                    break;
            }
            else
            {
                if (pos < sizeof(temp) - 1)
                {
                    temp[pos++] = c;
                }
            }
            i++;
        }

        if (db->jumlah < 100)
        {
            db->data[db->jumlah++] = o;
        }
        else
        {
            printf("Database obat penuh!\n");
            break;
        }

        baris++;
    }

    fclose(file);
}

Obat getObatById(DatabaseObat *db, int id)
{
    for (int i = 0; i < db->jumlah; i++)
    {
        if (db->data[i].id == id)
        {
            return db->data[i];
        }
    }
    // Jika tidak ditemukan, kembalikan nama "N/A"
    Obat kosong = {id, "N/A"};
    return kosong;
}

void printObat(DatabaseObat db)
{
    printf("\n");
    printf("=========== DAFTAR OBAT ===========\n");
    printf("| %-5s | %-20s |\n", "ID", "Nama Obat");
    printf("------------------------------------\n");
    for (int i = 0; i < db.jumlah; i++)
    {
        printf("| %-5d | %-4s |\n", db.data[i].id, db.data[i].nama);
    }
    printf("------------------------------------\n\n");
}

void saveObat(DatabaseObat *dob, const char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/obat.csv", nama_folder_tutup);
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file obat.csv\n");
        return;
    }

    fprintf(file, "obat_id;nama_obat\n");

    for (int i = 0; i < dob->jumlah; i++)
    {
        fprintf(file, "%d;%s", dob->data[i].id, dob->data[i].nama);
    }

    fclose(file);
}

void freeDatabaseObat(DatabaseObat *db)
{
    db->data = NULL;
    db->jumlah = 0;
    db->kapasitas = 0;
}