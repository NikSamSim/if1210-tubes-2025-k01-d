/* File : list_pasien.h */
/* ADT Pasien dan DatabasePasien */
/* Implementasi dalam bahasa C dengan alokasi dinamis */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list_Pasien.h"

/* ************ Konstruktor ************ */

/* Menginisialisasi database pasien kosong dengan kapasitas awal */
/* I.S. sembarang */
/* F.S. db_pasien terinisialisasi kosong dengan kapasitas awal, pasien dan struktur terkait siap digunakan */
void createDatabasePasien(DatabasePasien *db_pasien)
{
    db_pasien->pasien = (Pasien *)malloc(sizeof(Pasien) * MAX_CAPACITY);
    db_pasien->jumlah = 0;
    db_pasien->kapasitas = MAX_CAPACITY;

    for (int i = 0; i < MAX_CAPACITY; i++)
    {
        db_pasien->pasien[i].inventory.data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
        db_pasien->pasien[i].inventory.jumlah = 0;
        db_pasien->pasien[i].inventory.kapasitas = MAX_CAPACITY;
        createStack(&db_pasien->pasien[i].perut);
    }
}

/* ************ Operasi Add ************ */

/* Menambahkan pasien baru ke database, memperbesar kapasitas jika penuh */
/* I.S. db_pasien terdefinisi, pasien_baru siap ditambahkan */
/* F.S. pasien_baru masuk ke dalam db_pasien, kapasitas bertambah jika diperlukan */
void addNewPasien(DatabasePasien *db_pasien, Pasien pasien_baru)
{
    if (db_pasien->jumlah >= db_pasien->kapasitas)
    {
        db_pasien->kapasitas *= 2;
        Pasien *slot_baru = realloc(db_pasien->pasien, sizeof(Pasien) * db_pasien->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        db_pasien->pasien = slot_baru;
    }
    db_pasien->pasien[db_pasien->jumlah++] = pasien_baru;
}

/* ************ Skema Searching ************ */

/* Mencari indeks pasien berdasarkan username */
/* I.S. db_pasien terdefinisi, username valid */
/* F.S. Mengembalikan indeks pasien dengan username yang dicari atau -1 jika tidak ditemukan */
int searchPasienByUsername(DatabasePasien *db_pasien, const char *username)
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

/* Mencari indeks pasien berdasarkan id */
/* I.S. db_pasien terdefinisi, id_pasien valid */
/* F.S. Mengembalikan indeks pasien dengan id_pasien atau IDX_UNDEFF jika tidak ditemukan */
int searchPasienById(DatabasePasien *db_pasien, int id_pasien)
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (db_pasien->pasien[i].data->id == id_pasien)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

<<<<<<<< HEAD:src/adt/list_Pasien.c
boolean searchPasienByPenyakit(DatabasePasien *db_pasien, char penyakit[])
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

========
/* Mencari apakah ada pasien dengan riwayat penyakit tertentu */
/* I.S. db_pasien terisi, penyakit adalah string nama penyakit yang dicari */
/* F.S. Mengembalikan TRUE jika ada pasien yang memiliki riwayat penyakit tersebut, FALSE jika tidak */
/* Proses : Melakukan pencarian linear pada array pasien berdasarkan riwayat penyakit */
>>>>>>>> origin/main:src/c/adt-Pasien.c
void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(denah_rs.grid[row][col].pasien, &pasien);
            for (int i = 0; i < denah_rs.grid[row][col].pasien.size; i++)
            {

                int id_pasien = dequeue(&pasien);
                if (id_pasien == pasien_dicari->data->id)
                {
                    *ruangan = row * col + col;
                    *posisi = i + 1;
                    return;
                }
            }
        }
    }
    *ruangan = IDX_UNDEFF;
    *posisi = IDX_UNDEFF;
}

/* Mencari posisi pasien di dalam ruangan, mengembalikan indeks ruangan dan posisi pasien */
/* I.S. denah_rs dan db_pengguna_pasien terdefinisi, pasien_dicari valid */
/* F.S. ruangan dan posisi diisi jika pasien ditemukan, tidak berubah jika tidak ditemukan */
void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(denah_rs.grid[row][col].antrian, &pasien);
            for (int i = 0; i < denah_rs.grid[row][col].antrian.size; i++)
            {
                int id_pasien = dequeue(&pasien);
                if (id_pasien == pasien_dicari->data->id)
                {
                    *ruangan = row * col + col;
                    *posisi = i + 1;
                    return;
                }
            }
        }
    }
    *ruangan = IDX_UNDEFF;
    *posisi = IDX_UNDEFF;
}

/* Mendapatkan indeks ruangan tempat pasien berada sebagai pasien utama (head) */
/* I.S. denah_rs dan current_pasien valid */
/* F.S. Mengembalikan indeks ruangan pasien jika pasien berada di urutan paling depan di dalam ruangan atau IDX_UNDEFF jika tidak ditemukan */
int indeksRuanganPasien(Denah *denah_rs, Pasien *current_pasien)
{
    for (int i = 0; i < denah_rs->baris; i++)
    {
        for (int j = 0; j < denah_rs->kolom; j++)
        {
            Ruangan *ruangan_pasien = &denah_rs->grid[i][j];
            if (ruangan_pasien != NULL && ruangan_pasien->pasien.idx_head != NULL)
            {
                int id_pasien_terdepan = ruangan_pasien->pasien.idx_head->infoint;
                if (id_pasien_terdepan == current_pasien->data->id)
                {
                    return i * denah_rs->kolom + j;
                }
            }
        }
    }
    return IDX_UNDEFF;
}

<<<<<<<< HEAD:src/adt/list_Pasien.c
void sortingPenyakitAss(DatabasePasien *databaseSementara)
{
    for (int i = 0; i < databaseSementara->jumlah - 1; i++)
    {
        for (int j = 0; j < databaseSementara->jumlah - i - 1; j++)
        {
            if (strcmp(databaseSementara->pasien[j].data->username,
                       databaseSementara->pasien[j + 1].data->username) > 0)
            {
                // Tukar
                Pasien temp = databaseSementara->pasien[j];
                databaseSementara->pasien[j] = databaseSementara->pasien[j + 1];
                databaseSementara->pasien[j + 1] = temp;
            }
        }
    }
}

void sortingPenyakitDes(DatabasePasien *databaseSementara)
{
    for (int i = 0; i < databaseSementara->jumlah - 1; i++)
    {
        for (int j = 0; j < databaseSementara->jumlah - i - 1; j++)
        {
            if (strcmp(databaseSementara->pasien[j].data->username,
                       databaseSementara->pasien[j + 1].data->username) < 0)
            {
                // Tukar
                Pasien temp = databaseSementara->pasien[j];
                databaseSementara->pasien[j] = databaseSementara->pasien[j + 1];
                databaseSementara->pasien[j + 1] = temp;
            }
        }
    }
}

void copyDatabasePasien(const DatabasePasien *asal, DatabasePasien *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->pasien = (Pasien *)malloc(sizeof(Pasien) * tujuan->kapasitas);

    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->pasien[i] = asal->pasien[i];
    }
}

========
/* ************ Skema Delete ************ */

/* Menghapus pasien dari database dan pengguna terkait di database pengguna */
/* I.S. db_pengguna, db_pasien terdefinisi, indeks_pasien valid */
/* F.S. Pasien di indeks_pasien dan pengguna terkait dihapus dari database */
>>>>>>>> origin/main:src/c/adt-Pasien.c
void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, int indeks_pasien)
{
    int indeks_pengguna_dihapus = searchUserByUsername(db_pengguna, db_pasien->pasien[indeks_pasien].data->username);
    deleteUser(db_pengguna, indeks_pengguna_dihapus);
    for (int i = indeks_pasien; i < db_pasien->jumlah - 1; i++)
    {
        db_pasien->pasien[i] = db_pasien->pasien[i + 1];
    }
    db_pasien->jumlah--;
}

/* Menghapus pasien dari ruangan/antrian dan database */
/* I.S. semua parameter valid dan pasien mungkin berada di ruangan atau antrian */
/* F.S. Pasien dihapus dari ruangan/antrian dan database */
void deletePasien(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pasien *current_pasien, int indeks_pasien)
{
    int idx_ruangan_pasien = indeksRuanganPasien(denah_rs, current_pasien);
    int row = idx_ruangan_pasien / denah_rs->kolom;
    int col = idx_ruangan_pasien % denah_rs->kolom;

    int id_pasien_dihapus;

    int ruangan_pasien_diruangan;
    int posisi_pasien_diruangan;
    searchPasienInRuangan(*denah_rs, db_pasien, current_pasien, &ruangan_pasien_diruangan, &posisi_pasien_diruangan);

    // Pasien berada di dalam ruangan
    if (ruangan_pasien_diruangan != IDX_UNDEFF)
    {
        int indeks_pasien_inside = posisi_pasien_diruangan - 1;
        deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien.idx_head, indeks_pasien_inside, &indeks_pasien_inside);
        denah_rs->grid[row][col].pasien.size--;
    }
    else
    {
        int ruangan_pasien_antri;
        int posisi_pasien_diantrian;
        searchPasienInRuangan(*denah_rs, db_pasien, current_pasien, &ruangan_pasien_antri, &posisi_pasien_diantrian);
        // Pasien berasa di luar ruangan
        if (ruangan_pasien_antri != IDX_UNDEFF)
        {
            int indeks_pasien_diantrian = posisi_pasien_diantrian - 1;
            deleteAtLinkedListInt(&denah_rs->grid[row][col].antrian.idx_head, indeks_pasien_diantrian, &id_pasien_dihapus);
            denah_rs->grid[row][col].antrian.size--;
        }
        // else: Pasien tidak berada di luar antrian, tidak dilakukan proses penghapusan dari antrian
    }

    deletePasienFromDatabase(db_pengguna, db_pasien, indeks_pasien);
}

/* ************ Destruktor ************ */

/* Mengosongkan riwayat penyakit pasien */
/* I.S. p terdefinisi */
/* F.S. riwayat_penyakit pada pasien dikosongkan */
void freeRiwayatPenyakit(Pasien *p)
{
    if (p == NULL)
        return;
    p->riwayat_penyakit[0] = '\0';
}

/* Membebaskan memori database pasien */
/* I.S. db_pasien terdefinisi */
/* F.S. Memori yang dipakai oleh pasien dibebaskan, db_pasien menjadi kosong */
void freeDatabasePasien(DatabasePasien *db_pasien)
{
    free(db_pasien->pasien);
    db_pasien->pasien = NULL;
    db_pasien->jumlah = 0;
    db_pasien->kapasitas = 0;
}