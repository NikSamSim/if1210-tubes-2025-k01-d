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

/* ************ Pemrosesan file obat.csv ************ */

/* Membaca data obat dari file di folder `folder_name` dan memuatnya ke dalam database obat */
/* I.S. Database obat mungkin kosong */
/* F.S. Database obat terisi sesuai isi file */
void loadObat(const char *folder_name, DatabaseObat *db_pengguna)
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

        if (db_pengguna->jumlah < 100)
        {
            db_pengguna->data[db_pengguna->jumlah++] = o;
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

/* Menyimpan data obat ke dalam file di folder `nama_folder_tutup` */
/* I.S. Database obat telah terisi */
/* F.S. Data obat tersimpan ke file dalam folder tujuan */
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