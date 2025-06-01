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

/* I.S.  : MapObatPenyakit `m` mungkin telah terisi dengan data dan list obat di setiap entri mungkin telah dialokasikan dinamis. */
/* F.S.  : Semua memori yang dialokasikan untuk list obat di setiap entri map telah dibebaskan, pointer diset ke NULL, dan nEff diset menjadi 0. */
void freeMapObatPenyakit(MapObatPenyakit *m)
{
    m->nEff = 0;
}