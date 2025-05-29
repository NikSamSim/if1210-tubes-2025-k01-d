#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_Obat/list_Obat.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"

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
        if (idx == -1)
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