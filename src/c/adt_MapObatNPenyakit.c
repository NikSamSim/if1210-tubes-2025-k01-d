/* File     : adt_MapObatNPenyakit.c */
/* ADT MapObatPenyakit */
/* Implementasi dalam bahasa C */
/* Menyimpan hubungan many-to-many antara penyakit dan obat dalam struktur map */
/* Setiap entri map berisi id penyakit dan daftar obat yang terkait (dengan urutan minum) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. terbentuk MapObatPenyakit kosong dengan nEff = 0 dan list obat pada tiap entri sudah diinisialisasi */
void createMapObatPenyakit(MapObatPenyakit *m)
{
    m->nEff = 0;
    for (int i = 0; i < MAX_MAP; i++)
    {
        m->data[i].id_penyakit = IDX_UNDEFF;
        m->data[i].list_obat.data = (Obat *)malloc(sizeof(Obat) * MAX_LIST);
        m->data[i].list_obat.jumlah = 0;
        m->data[i].list_obat.kapasitas = MAX_LIST;
    }
}

/* ************ Operasi Output ************ */

/* Mencetak seluruh data obat-penyakit dalam map */
void printMapObatPenyakit(MapObatPenyakit *map)
{
    printf("\n=== Data Obat Penyakit ===\n");
    for (int i = 0; i < map->nEff; i++)
    {
        MapEntry *entry = &map->data[i];
        printf("Penyakit ID: %d\n", entry->id_penyakit);
        printf("Daftar Obat (urutan minum):\n");
        for (int j = 0; j < entry->list_obat.jumlah; j++)
        {
            Obat *o = &entry->list_obat.data[j];
            printf("  Urutan %d: Obat ID %d, Nama: %s\n", j + 1, o->id, o->nama);
        }
        printf("\n");
    }
}

/* ************ Pemrosesan File obat_penyakit.csv ************ */

/* I.S. file .csv berisi data relasi obat-penyakit tersedia dan valid */
/* F.S. Relasi antara penyakit dan obat dalam DatabasePenyakit terisi */
/* Proses: Membaca file eksternal .csv dan menghubungkan obat dengan penyakit sesuai file */
void loadObatPenyakit(char *folder_name, DatabaseObat *db_penggunaO, MapObatPenyakit *db_penggunaOP)
{
    char filename[100];
    sprintf(filename, "%s/obat_penyakit.csv", folder_name);
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Gagal membuka file %s\n", filename);
        return;
    }

    char line[256];
    int isHeader = 1;

    while (fgets(line, sizeof(line), fp))
    {
        if (isHeader)
        {
            isHeader = 0;
            continue;
        }

        int fields[3] = {0, 0, 0};
        int fieldIndex = 0;
        int currentNumber = 0;
        int i = 0;

        while (line[i] != '\0' && line[i] != '\n')
        {
            if (line[i] >= '0' && line[i] <= '9')
            {
                currentNumber = currentNumber * 10 + (line[i] - '0');
            }
            else if (line[i] == ';')
            {
                if (fieldIndex < 3)
                {
                    fields[fieldIndex++] = currentNumber;
                }
                currentNumber = 0;
            }
            i++;
        }
        if (fieldIndex < 3)
            fields[fieldIndex] = currentNumber;

        int obat_id = fields[0];
        int penyakit_id = fields[1];
        int urutan_minum = fields[2];

        Obat obat = getObatById(db_penggunaO, obat_id);

        int idx = searchPenyakitDiMapById(db_penggunaOP, penyakit_id);
        if (idx == IDX_UNDEFF)
        {
            idx = db_penggunaOP->nEff;
            if (idx >= MAX_MAP)
            {
                printf("MapObatPenyakit penuh!\n");
                break;
            }
            db_penggunaOP->data[idx].id_penyakit = penyakit_id;
            createListObat(&db_penggunaOP->data[idx].list_obat);
            db_penggunaOP->nEff++;
        }

        ListObat *list = &db_penggunaOP->data[idx].list_obat;

        if (list->jumlah == 0)
        {
            insertLastListObat(list, &obat);
        }
        else
        {
            int insertPos = urutan_minum - 1;

            if (insertPos > list->jumlah)
                insertPos = list->jumlah;

            insertAtListObat(list, &obat, insertPos);
        }
    }

    fclose(fp);
}

/* I.S. DatabasePenyakit berisi relasi antara obat dan penyakit */
/* F.S. File .csv berisi representasi relasi tersebut tersimpan */
/* Proses: Menulis semua relasi penyakit-obat dari DatabasePenyakit ke dalam file eksternal */
void saveObatPenyakit(MapObatPenyakit *db_penggunaOP, const char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/obat_penyakit.csv", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp, "obat_id;penyakit_id;urutan_minum\n");

    for (int i = 0; i < db_penggunaOP->nEff; i++)
    {
        MapEntry *entry = &db_penggunaOP->data[i];
        for (int j = 0; j < entry->list_obat.jumlah; j++)
        {
            Obat *o = &entry->list_obat.data[j];
            int urutan = j + 1;
            fprintf(fp, "%d;%d;%d\n", o->id, entry->id_penyakit, urutan);
        }
    }
    fclose(fp);
}