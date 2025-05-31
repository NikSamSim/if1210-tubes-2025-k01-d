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