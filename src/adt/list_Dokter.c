/* File : adt_Dokter.c */
/* ADT Dokter dan DatabaseDokter */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <list_Dokter.h>

/* ************ Konstruktor ************ */

/* I.S. sembarang */
/* F.S. Terbentuk database dokter kosong dengan kapasitas awal MAX_CAPACITY */
void createDatabaseDokter(DatabaseDokter *db_dokter)
{
    db_dokter->dokter = (Dokter *)malloc(sizeof(Dokter) * MAX_CAPACITY);
    db_dokter->jumlah = 0;
    db_dokter->kapasitas = MAX_CAPACITY;
}

/* ************ Getter ************ */

/* Mengembalikan indeks linear ruangan tempat dokter ke-i berada */
int ruanganDokter(DatabaseDokter *db_dokter, int i)
{
    return db_dokter->dokter[i].ruang;
}

/* Mengembalikan string posisi ruangan dokter ke-i dalam format 'A1', 'B3', dst, atau "-" jika belum punya ruangan */
char *ruanganDokterStr(Denah *d, DatabaseDokter *db_dokter, int i)
{
    static char ruanganStr[20];
    int ruang = ruanganDokter(db_dokter, i);
    if (ruang == IDX_UNDEFF)
    {
        strcpy(ruanganStr, "-");
    }
    else
    {
        int row = ruang / d->kolom;
        int col = ruang % d->kolom;
        sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
    }
    return ruanganStr;
}

<<<<<<<< HEAD:src/adt/list_Dokter.c
void addNewDokter(DatabaseDokter *db_dokter, Pengguna p)
========
/* ************ Operasi Add ************ */

/* Menambahkan dokter baru ke database berdasarkan data Pengguna */
/* I.S. db_dokter terdefinisi */
/* F.S. Dokter baru ditambahkan ke database. Jika kapasitas penuh, diperbesar secara dinamis */
void addNewDokter(DatabaseDokter *db_dokter, Pengguna *p, int aura)
>>>>>>>> origin/main:src/c/adt-Dokter.c
{
    if (db_dokter->jumlah >= db_dokter->kapasitas)
    {
        db_dokter->kapasitas *= 2;
        Dokter *slot_baru = realloc(db_dokter->dokter, sizeof(Dokter) * db_dokter->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_dokter->dokter = slot_baru;
    }

    Dokter dokter_baru;
    dokter_baru.data = malloc(sizeof(Pengguna));
    if (dokter_baru.data == NULL)
    {
        fprintf(stderr, "Gagal malloc untuk dokter_baru.data\n");
        exit(EXIT_FAILURE);
    }
    dokter_baru.data = p;
    dokter_baru.ruang = -1;
    dokter_baru.aura = aura;
    dokter_baru.biaya = randomNumber(20, 50);

    db_dokter->dokter[db_dokter->jumlah++] = dokter_baru;
}

/* *** Skema Searching *** */

/* Mengirim indeks dokter dengan username yang sesuai, atau IDX_UNDEFF jika tidak ditemukan */
int searchDokterByUsername(DatabaseDokter *db_dokter, const char *username)
{
    for (int i = 0; i < db_dokter->jumlah; i++)
    {
        if (strcmp(db_dokter->dokter[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mengirim indeks dokter dengan ID yang sesuai, atau IDX_UNDEFF jika tidak ditemukan */
int searchDokterById(DatabaseDokter *db_dokter, int id_dokter)
{
    for (int i = 0; i < db_dokter->jumlah; i++)
    {
        if (db_dokter->dokter[i].data->id == id_dokter)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mengirim indeks linear ruangan tempat dokter berada berdasarkan pengguna saat ini,
   atau IDX_UNDEFF jika tidak ditemukan */
int searchRuanganDokter(Denah *denah_rs, Pengguna *current_user)
{
    for (int r = 0; r < denah_rs->baris; r++)
    {
        for (int c = 0; c < denah_rs->kolom; c++)
        {
            if (denah_rs->grid[r][c].dokter != NULL &&
                denah_rs->grid[r][c].dokter->data->id == current_user->id)
            {
                return r + (c * denah_rs->baris);
            }
        }
    }
    return IDX_UNDEFF;
}

<<<<<<<< HEAD:src/adt/list_Dokter.c
void swapDokter(Dokter *a, Dokter *b)
{
    Dokter temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void sortDokter(Dokter arr[], int n, int mode, int ascending)
{
    int i;
    int j;
    int hasil;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (mode == 1)
            {
                hasil = arr[j].data->id - arr[j + 1].data->id;
            }
            else
            {
                hasil = bandingkanNama(arr[j].data->username, arr[j + 1].data->username);
            }

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
            {
                swapDokter(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void copyDatabaseDokter(const DatabaseDokter *asal, DatabaseDokter *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->dokter = (Dokter *)malloc(sizeof(Dokter) * tujuan->kapasitas);
    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->dokter[i] = asal->dokter[i];
    }
}

========
/* ************ Dealokasi ************ */

/* Membebaskan memori dinamis yang digunakan oleh database dokter */
/* I.S. db_dokter terdefinisi */
/* F.S. Memori dibebaskan dan pointer diset ke NULL */
>>>>>>>> origin/main:src/c/adt-Dokter.c
void freeDatabaseDokter(DatabaseDokter *db_dokter)
{
    free(db_dokter->dokter);
    db_dokter->dokter = NULL;
    db_dokter->jumlah = 0;
    db_dokter->kapasitas = 0;
}