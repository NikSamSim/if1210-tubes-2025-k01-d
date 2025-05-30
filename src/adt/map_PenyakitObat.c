#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map_ObatPenyakit.h"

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