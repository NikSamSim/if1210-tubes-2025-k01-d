/* File     : map_ObatPenyakit.h */
/* ADT MapObatPenyakit */
/* Implementasi dalam bahasa C */
/* Menyimpan hubungan many-to-many antara penyakit dan obat dalam struktur map */
/* Setiap entri map berisi id penyakit dan daftar obat yang terkait (dengan urutan minum) */

#ifndef MAP_PENYAKITOBAT_H
#define MAP_PENYAKITOBAT_H

#include "boolean.h"
#include "list_Obat.h"
#include "list_Penyakit.h"
#include "list_Inventory.h"

#define MAX_MAP 100
#define MAX_LIST 50
#define IDX_UNDEFF -1

/* *** Definisi Type *** */
typedef struct
{
    int id_penyakit;
    ListObat list_obat; /* List obat terkait dengan penyakit ini */
} MapEntry;

typedef struct
{
    MapEntry data[MAX_MAP];
    int nEff; /* jumlah entri efektif */
} MapObatPenyakit;

/* ************ Konstruktor ************ */
void createMapObatPenyakit(MapObatPenyakit *m);
/* I.S. sembarang */
/* F.S. terbentuk MapObatPenyakit kosong dengan nEff = 0 dan list obat pada tiap entri sudah diinisialisasi */

/* ************ Operasi Output ************ */
void printMapObatPenyakit(MapObatPenyakit *map);
/* Mencetak seluruh data obat-penyakit dalam map */

#endif