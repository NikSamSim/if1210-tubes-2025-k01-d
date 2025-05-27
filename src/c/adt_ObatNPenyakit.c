#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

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

void loadObatPenyakit(char *folder_name, DatabaseObat *dbO, MapObatPenyakit *dbOP)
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

        Obat obat = getObatById(dbO, obat_id);

        int idx = searchPenyakitDiMapById(dbOP, penyakit_id);
        if (idx == -1)
        {
            idx = dbOP->nEff;
            if (idx >= MAX_MAP)
            {
                printf("MapObatPenyakit penuh!\n");
                break;
            }
            dbOP->data[idx].id_penyakit = penyakit_id;
            createListObat(&dbOP->data[idx].list_obat);
            dbOP->nEff++;
        }

        ListObat *list = &dbOP->data[idx].list_obat;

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

void saveObatPenyakit(MapObatPenyakit *dbOP, const char *nama_folder_tutup)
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

    for (int i = 0; i < dbOP->nEff; i++)
    {
        MapEntry *entry = &dbOP->data[i];
        for (int j = 0; j < entry->list_obat.jumlah; j++)
        {
            Obat *o = &entry->list_obat.data[j];
            int urutan = j + 1;
            fprintf(fp, "%d;%d;%d\n", o->id, entry->id_penyakit, urutan);
        }
    }
    fclose(fp);
}