#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list_Pasien.h"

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

void adb_dokterNewPasien(DatabasePasien *db_pasien, Pasien pasien_baru)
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

int searchPasien(DatabasePasien *db_pasien, const char *username)
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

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

boolean searchPasienByPenyakit(DatabasePasien *db_pasien, char penyakit[])
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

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

int indeksRuanganPasien(Denah *denah_rs, Pasien *current_pasien)
{
    for (int i = 0; i < denah_rs->baris; i++)
    {
        for (int j = 0; j < denah_rs->kolom; j++)
        {
            Ruangan *ruangan_pasien = &denah_rs->grid[i][j];
            if (ruangan_pasien != NULL && ruangan_pasien->pasien.idxHead != NULL)
            {
                int id_pasien_terdepan = ruangan_pasien->pasien.idxHead->infoint;
                if (id_pasien_terdepan == current_pasien->data->id)
                {
                    return i * denah_rs->kolom + j;
                }
            }
        }
    }
    return IDX_UNDEFF;
}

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

void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, int indeks_pasien)
{
    int indeks_pengguna_dihapus = searchUser(db_pengguna, db_pasien->pasien[indeks_pasien].data->username);
    deleteUser(db_pengguna, indeks_pengguna_dihapus);
    for (int i = indeks_pasien; i < db_pasien->jumlah - 1; i++)
    {
        db_pasien->pasien[i] = db_pasien->pasien[i + 1];
    }
    db_pasien->jumlah--;
}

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
        deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien.idxHead, indeks_pasien_inside, &indeks_pasien_inside);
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
            deleteAtLinkedListInt(&denah_rs->grid[row][col].antrian.idxHead, indeks_pasien_diantrian, &id_pasien_dihapus);
            denah_rs->grid[row][col].antrian.size--;
        }
        // else: Pasien tidak berada di luar antrian, tidak dilakukan proses penghapusan dari antrian
    }

    deletePasienFromDatabase(db_pengguna, db_pasien, indeks_pasien);
}

void freeRiwayatPenyakit(Pasien *p)
{
    if (p == NULL)
        return;
    p->riwayat_penyakit[0] = '\0';
}

void freeDatabasePasien(DatabasePasien *db_pasien)
{
    free(db_pasien->pasien);
    db_pasien->pasien = NULL;
    db_pasien->jumlah = 0;
    db_pasien->kapasitas = 0;
}