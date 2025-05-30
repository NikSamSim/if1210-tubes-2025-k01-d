/* File     : adt_Penyakit.c */
/* ADT Penyakit dan DatabasePenyakit */
/* Implementasi dalam bahasa C dengan alokasi dinamis */
/* Menyediakan fungsi untuk membuat, membaca dari file, mencari, mencetak, menyimpan, dan membebaskan memori database penyakit */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. terbentuk DatabasePenyakit kosong dengan kapasitas MAX_CAPACITY */
void createDatabasePenyakit(DatabasePenyakit *db_pengguna)
{
    db_pengguna->data = (Penyakit *)malloc(sizeof(Penyakit) * MAX_CAPACITY);
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = MAX_CAPACITY;
}

/* ************ Operasi Pencarian ************ */

/* Mencari indeks penyakit berdasarkan nama, mengembalikan IDX_UNDEFF jika tidak ditemukan */
int searchPenyakitByNama(DatabasePenyakit *db_penyakit, const char *nama_penyakit)
{
    for (int i = 0; i < db_penyakit->jumlah; i++)
    {
        if (strcmp(db_penyakit->data[i].nama_penyakit, nama_penyakit) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mencari indeks penyakit di map obat-penyakit berdasarkan indeks penyakit */
int searchIndeksPenyakitdiMap(MapObatPenyakit *m, int idx)
{
    for (int i = 0; i < m->nEff; i++)
    {
        if (m->data[i].id_penyakit == idx)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mencari indeks penyakit di map obat-penyakit berdasarkan id penyakit */
int searchPenyakitDiMapById(MapObatPenyakit *map, int id_penyakit)
{
    for (int i = 0; i < map->nEff; i++)
    {
        if (map->data[i].id_penyakit == id_penyakit)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* ************ Operasi Output ************ */

/* Mencetak daftar penyakit yang ada */
void printPenyakit(DatabasePenyakit db_pengguna)
{
    printf("\n");
    printf("=========== DAFTAR PENYAKIT ===========\n");
    printf("| ID | Nama Penyakit       | Suhu (°C)     | Sistolik (mmHg) |\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < db_pengguna.jumlah; i++)
    {
        printf("| %-2d | %-20s | %.1f - %.1f | %3d - %3d        |\n",
               db_pengguna.data[i].id_penyakit,
               db_pengguna.data[i].nama_penyakit,
               db_pengguna.data[i].suhu_tubuh_min,
               db_pengguna.data[i].suhu_tubuh_max,
               db_pengguna.data[i].tekanan_darah_sistolik_min,
               db_pengguna.data[i].tekanan_darah_sistolik_max);
    }
    printf("---------------------------------------------------------------\n");
}

/* ************ Destruktor ************ */

/* Membebaskan memori yang dialokasikan untuk DatabasePenyakit */
void freeDatabasePenyakit(DatabasePenyakit *db_pengguna)
{
    free(db_pengguna->data);
    db_pengguna->data = NULL;
    db_pengguna->jumlah = 0;
    db_pengguna->kapasitas = 0;
}

/* ************ Pemrosesan file penyakit.csv ************ */

/* Membaca data penyakit dari file di folder `folder_name` dan memuatnya ke dalam database penyakit */
/* I.S. Database penyakit mungkin kosong */
/* F.S. Database penyakit terisi sesuai isi file */
void loadPenyakit(const char *folder_name, DatabasePenyakit *db_pengguna)
{
    char filename[100];
    sprintf(filename, "%s/penyakit.csv", folder_name);
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char buffer[100];
    int buf_idx = 0;
    int ch;
    int col = 0;
    Penyakit p;

    db_pengguna->jumlah = 0;

    // Lewati header baris pertama
    while ((ch = fgetc(file)) != EOF && ch != '\n')
        ;

    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == ';' || ch == '\n')
        {
            buffer[buf_idx] = '\0';
            switch (col)
            {
            case 0:
                p.id_penyakit = atoi(buffer);
                break;
            case 1:
                strncpy(p.nama_penyakit, buffer, sizeof(p.nama_penyakit));
                p.nama_penyakit[sizeof(p.nama_penyakit) - 1] = '\0';
                break;
            case 2:
                p.suhu_tubuh_min = atof(buffer);
                break;
            case 3:
                p.suhu_tubuh_max = atof(buffer);
                break;
            case 4:
                p.tekanan_darah_sistolik_min = atoi(buffer);
                break;
            case 5:
                p.tekanan_darah_sistolik_max = atoi(buffer);
                break;
            case 6:
                p.tekanan_darah_diastolik_min = atoi(buffer);
                break;
            case 7:
                p.tekanan_darah_diastolik_max = atoi(buffer);
                break;
            case 8:
                p.detak_jantung_min = atoi(buffer);
                break;
            case 9:
                p.detak_jantung_max = atoi(buffer);
                break;
            case 10:
                p.saturasi_oksigen_min = atof(buffer);
                break;
            case 11:
                p.saturasi_oksigen_max = atof(buffer);
                break;
            case 12:
                p.kadar_gula_darah_min = atof(buffer);
                break;
            case 13:
                p.kadar_gula_darah_max = atof(buffer);
                break;
            case 14:
                p.berat_badan_min = atof(buffer);
                break;
            case 15:
                p.berat_badan_max = atof(buffer);
                break;
            case 16:
                p.tinggi_badan_min = atoi(buffer);
                break;
            case 17:
                p.tinggi_badan_max = atoi(buffer);
                break;
            case 18:
                p.kadar_kolesterol_min = atoi(buffer);
                break;
            case 19:
                p.kadar_kolesterol_max = atoi(buffer);
                break;
            case 20:
                p.trombosit_min = atoi(buffer);
                break;
            case 21:
                p.trombosit_max = atoi(buffer);
                break;
            }

            buf_idx = 0;
            col++;

            if (ch == '\n')
            {
                if (db_pengguna->jumlah < MAX_CAPACITY)
                {
                    db_pengguna->data[db_pengguna->jumlah++] = p;
                }
                col = 0;
            }
        }
        else
        {
            if (buf_idx < sizeof(buffer) - 1)
            {
                buffer[buf_idx++] = ch;
            }
        }
    }

    // Simpan baris terakhir jika tidak diakhiri newline
    if (buf_idx > 0 && col == 22)
    {
        buffer[buf_idx] = '\0';
        p.trombosit_max = atoi(buffer);
        if (db_pengguna->jumlah < MAX_CAPACITY)
        {
            db_pengguna->data[db_pengguna->jumlah++] = p;
        }
    }

    fclose(file);
}

/* I.S. DatabasePenyakit terdefinisi dan berisi data penyakit */
/* F.S. File .csv berisi representasi data dari DatabasePenyakit tersimpan */
/* Proses: Menulis seluruh isi DatabasePenyakit ke dalam file eksternal .csv */
void savePenyakit(DatabasePenyakit *db_penyakit, const char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/penyakit.csv", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp,
            "id;nama_penyakit;suhu_tubuh_min;suhu_tubuh_max;"
            "tekanan_darah_sistolik_min;tekanan_darah_sistolik_max;"
            "tekanan_darah_diastolik_min;tekanan_darah_diastolik_max;"
            "detak_jantung_min;detak_jantung_max;"
            "saturasi_oksigen_min;saturasi_oksigen_max;"
            "kadar_gula_darah_min;kadar_gula_darah_max;"
            "berat_badan_min;berat_badan_max;"
            "tinggi_badan_min;tinggi_badan_max;"
            "kadar_kolesterol_min;kadar_kolesterol_max;"
            "trombosit_min;trombosit_max\n");

    for (int i = 0; i < db_penyakit->jumlah; i++)
    {
        Penyakit *p = &db_penyakit->data[i];
        fprintf(fp,
                "%d;%s;%.1f;%.1f;%d;%d;%d;%d;%d;%d;%.1f;%.1f;%.1f;%.1f;%.1f;%.1f;%d;%d;%d;%d;%d;%d\n",
                p->id_penyakit,
                p->nama_penyakit,
                p->suhu_tubuh_min,
                p->suhu_tubuh_max,
                p->tekanan_darah_sistolik_min,
                p->tekanan_darah_sistolik_max,
                p->tekanan_darah_diastolik_min,
                p->tekanan_darah_diastolik_max,
                p->detak_jantung_min,
                p->detak_jantung_max,
                p->saturasi_oksigen_min,
                p->saturasi_oksigen_max,
                p->kadar_gula_darah_min,
                p->kadar_gula_darah_max,
                p->berat_badan_min,
                p->berat_badan_max,
                p->tinggi_badan_min,
                p->tinggi_badan_max,
                p->kadar_kolesterol_min,
                p->kadar_kolesterol_max,
                p->trombosit_min,
                p->trombosit_max);
    }
    fclose(fp);
}