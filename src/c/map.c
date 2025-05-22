#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createMap(MapObatPenyakit *m)
{
    m->nEff = 0;
    for (int i = 0; i < MAX_MAP; i++)
    {
        m->data[i].id_penyakit = NULL;
        m->data[i].list_obat.data = NULL;
        m->data[i].list_obat.jumlah = 0;
        m->data[i].list_obat.kapasitas = 0;
    }
}

boolean isMapFull(MapObatPenyakit *m)
{
    return m->nEff == MAX_MAP;
}

boolean isMapEmpty(MapObatPenyakit *m)
{
    return m->nEff == 0;
}

int searchPenyakitInMap(const MapObatPenyakit *map, int id_penyakit)
{
    for (int i = 0; i < map->nEff; i++)
    {
        if (map->data[i].id_penyakit == id_penyakit)
        {
            return i;
        }
    }
    return -1;
}

Obat *getValues(MapObatPenyakit *m, const char *key, int *valuesofkey_count)
{
    int idx = searchInMap(m, key);
    if (idx != -1)
    {
        *valuesofkey_count = m->data[idx].list_obat.jumlah;
        return m->data[idx].list_obat.data;
    }
    *valuesofkey_count = 0;
    return NULL;
}

void freeMap(MapObatPenyakit *m)
{
    for (int i = 0; i < m->nEff; i++)
    {
        free(m->data[i].id_penyakit);
        free(m->data[i].list_obat.data);
        m->data[i].id_penyakit = NULL;
        m->data[i].list_obat.data = NULL;
        m->data[i].list_obat.jumlah = 0;
        m->data[i].list_obat.kapasitas = 0;
    }
    m->nEff = 0;
}
