#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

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

void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pengguna_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(denah_rs.grid[row][col].pasien, &pasien);
            for (int i = 0; i < denah_rs.grid[row][col].jumlah_pasien; i++)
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
            for (int i = 0; i < denah_rs.grid[row][col].jumlah_antrian; i++)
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

void deletePasienFromDatabase(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, int idx)
{
    int idx_pasien_dihapus = searchUser(db_pengguna, db_pasien->pasien[idx].data->username);
    deleteUser(db_pengguna, idx_pasien_dihapus);
    for (int i = idx; i < db_pasien->jumlah - 1; i++)
    {
        db_pasien->pasien[i] = db_pasien->pasien[i + 1];
    }
    db_pasien->jumlah--;
}

void deletePasien(Denah *denah_rs, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pasien *current_pasien, int idx, Pengguna *current_user, boolean *status_login)
{
    int idx_ruangan_pasien = indeksRuanganPasien(denah_rs, current_pasien);
    int row = idx_ruangan_pasien / denah_rs->kolom;
    int col = idx_ruangan_pasien % denah_rs->kolom;

    int id_pasien_dihapus;

    int ruangan_pasien_inside;
    int posisi_pasien_inside;
    searchPasienInRuangan(*denah_rs, db_pasien, current_pasien, &ruangan_pasien_inside, &posisi_pasien_inside);

    if (ruangan_pasien_inside != IDX_UNDEFF)
    {
        int indeks_pasien_inside = posisi_pasien_inside - 1;
        deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien.idxHead, indeks_pasien_inside, &indeks_pasien_inside);
    }
    else
    {
        int ruangan_pasien_antri;
        int posisi_pasien_diantrian;
        searchPasienInRuangan(*denah_rs, db_pasien, current_pasien, &ruangan_pasien_antri, &posisi_pasien_diantrian);
        if (ruangan_pasien_antri != IDX_UNDEFF)
        {
            int indeks_pasien_diantrian = posisi_pasien_diantrian - 1;
            deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien.idxHead, indeks_pasien_diantrian, &id_pasien_dihapus);
        }
    }

    deletePasienFromDatabase(db_pengguna, db_pasien, idx);
    *status_login = FALSE;
    strcpy(current_user->username, "");
    strcpy(current_user->role, "");

    printf("Nyawa habis! Anda dikeluarkan dari rumah sakit.\n");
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