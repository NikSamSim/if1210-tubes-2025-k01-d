#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void createDatabasePasien(DatabasePasien *dp)
{
    dp->pasien = (Pasien *)malloc(sizeof(Pasien) * MAX_CAPACITY);
    dp->jumlah = 0;
    dp->kapasitas = MAX_CAPACITY;

    for (int i = 0; i < MAX_CAPACITY; i++)
    {
        dp->pasien[i].inventory.data = (Obat *)malloc(sizeof(Obat) * MAX_CAPACITY);
        dp->pasien[i].inventory.jumlah = 0;
        dp->pasien[i].inventory.kapasitas = MAX_CAPACITY;
        createStack(&dp->pasien[i].perut);
    }
}

void addNewPasien(DatabasePasien *dp, Pasien pasien_baru)
{
    if (dp->jumlah >= dp->kapasitas)
    {
        dp->kapasitas *= 2;
        Pasien *slot_baru = realloc(dp->pasien, sizeof(Pasien) * dp->kapasitas);
        if (slot_baru == NULL)
        {
            fprintf(stderr, "Gagal memperluas memori.\n");
            exit(EXIT_FAILURE);
        }
        dp->pasien = slot_baru;
    }
    dp->pasien[dp->jumlah++] = pasien_baru;
}

int searchPasien(DatabasePasien *dp, const char *username)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (strcmp(dp->pasien[i].data->username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

int searchPasienById(DatabasePasien *dp, int id_pasien)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (dp->pasien[i].data->id == id_pasien)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

void searchPasienInRuangan(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(&denah_rs.grid[row][col].pasien, &pasien);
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

void searchPasienInAntrian(Denah denah_rs, DatabasePasien *db_pasien, Pasien *pasien_dicari, int *ruangan, int *posisi)
{
    for (int row = 0; row < denah_rs.baris; row++)
    {
        for (int col = 0; col < denah_rs.kolom; col++)
        {
            Queue pasien;
            createQueue(&pasien);
            copyQueue(&denah_rs.grid[row][col].antrian, &pasien);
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

void printPasien(DatabasePasien *dp)
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        printf("%s\n", dp->pasien[i].data->username);
    }
}

void deletePasien(DatabasePasien *dp, int idx)
{
    for (int i = idx; i < dp->jumlah - 1; i++)
    {
        dp->pasien[i] = dp->pasien[i + 1];
    }
    dp->jumlah--;
}

void freeDatabasePasien(DatabasePasien *dp)
{
    free(dp->pasien);
    dp->pasien = NULL;
    dp->jumlah = 0;
    dp->kapasitas = 0;
}
void printNyawa(int nyawa)
{
    for (int i = 0; i < 3; i++)
    {
        if (i < nyawa)
            printf("🔴");
        else
            printf("⚫");
    }
    printf("\n");
}

void freeRiwayatPenyakit(Pasien *p)
{
    if (p == NULL)
        return;
    p->riwayat_penyakit[0] = '\0';
}

boolean compareListObat(Stack *perut, ListObat list_obat_dokter)
{
    if (perut->idx_top + 1 != list_obat_dokter.jumlah)
    {
        return FALSE;
    }

    int n = list_obat_dokter.jumlah;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(perut->data[i]->nama, list_obat_dokter.data[i].nama) != 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

void printInventory(DatabasePengguna *db, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int found = searchPasien(dp, current_user->username);
    if (found == -1)
    {
        printf("Pasien tidak ditemukan.\n");
        return;
    }

    Pasien *pasien = &dp->pasien[found];

    if (pasien->inventory.jumlah == 0)
    {
        printf("Inventory kosong!\n");
        return;
    }

    printf("Isi inventory:\n");
    for (int i = 0; i < pasien->inventory.jumlah; i++)
    {
        if (i > 0)
            printf(" -> ");
        printf("%s", pasien->inventory.data[i].nama);
    }
    printf("\n");
}

int idxRuanganPasien(Denah *denah_rs, Pasien *current_pasien)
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

void antrianSaya(Denah denah_rs, DatabasePasien db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int indeks_pasien = searchPasienById(&db_pasien, current_user->id);
    Pasien saya = db_pasien.pasien[indeks_pasien];
    int ruangan_saya_inside;
    int posisi_saya_inside;
    searchPasienInRuangan(denah_rs, &db_pasien, &saya, &ruangan_saya_inside, &posisi_saya_inside);

    if (ruangan_saya_inside != IDX_UNDEFF)
    {
        printf("Anda sedang berada di dalam ruangan dokter!\n");
    }

    else
    {
        int ruangan_saya_outside;
        int posisi_saya_outside;
        searchPasienInAntrian(denah_rs, &db_pasien, &saya, &ruangan_saya_outside, &posisi_saya_outside);
        if (ruangan_saya_outside == IDX_UNDEFF)
        {
            printf("Anda belum terdaftar dalam antrian check-up!\n");
        }
        else
        {
            int row = ruangan_saya_outside / denah_rs.kolom;
            int col = ruangan_saya_outside % denah_rs.kolom;
            static char ruanganStr[20];
            printf("Status antrian Anda:\n");
            printf("Dokter: %s\n", denah_rs.grid[row][col].dokter->data->username);
            sprintf(ruanganStr, "%c%d", 'A' + row, col + 1);
            printf("Ruangan: %s\n", ruanganStr);
            printf("Posisi antrian: %d dari %d\n", posisi_saya_outside, denah_rs.grid[row][col].jumlah_antrian);
        }
    }
};

void minumObat(Denah *denah_rs, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int idx = searchPasien(dp, current_user->username);

    if (idx == -1)
    {
        printf("Data pasien milik Anda tidak ditemukan.\n");
        return;
    }
    Pasien *current_pasien = &dp->pasien[idx];
    ListObat *inventory = &current_pasien->inventory;
    Stack *perut = &current_pasien->perut;

    if (strlen(current_pasien->riwayat_penyakit) == 0)
    {
        printf("\nAnda belum terdiagnosis penyakit apapun!\n");
        return;
    }

    if (inventory->jumlah == 0)
    {
        printf("Inventory kosong! Tidak ada obat untuk diminum.\n");
        return;
    }

    printf("\n============ DAFTAR OBAT ============\n");
    for (int i = 0; i < inventory->jumlah; i++)
    {
        printf("%d. %s\n", i + 1, inventory->data[i].nama);
    }

    printf("Pilih obat untuk diminum: ");
    int x;
    scanf("%d", &x);
    x--;

    int indeks_penyakit = searchPenyakitByNama(dpy, current_pasien->riwayat_penyakit);
    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, dpy->data[indeks_penyakit].id_penyakit);
    ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;

    char nama_obat_diminum[MAX_STRING];
    strcpy(nama_obat_diminum, inventory->data[x].nama);

    if (x >= 0 && x < inventory->jumlah)
    {
        push(perut, &inventory->data[x]);
        printf("GLEKGLEKGLEK... %s berhasil diminum!!!\n", inventory->data[x].nama);
        Obat o;
        deleteAtListObat(inventory, &o, x);

        int idx_last = lengthStack(perut) - 1;
        boolean cek = (strcmp(nama_obat_diminum, list_obat_dokter->data[idx_last].nama) == 0);
        if (!cek)
        {
            printf("Gawat! Anda salah minum obat!\n");
            current_pasien->nyawa--;
        }
        printNyawa(current_pasien->nyawa);
        if (current_pasien->nyawa == 0)
        {
            int idx_ruangan_pasien = idxRuanganPasien(denah_rs, current_pasien);
            int row = idx_ruangan_pasien / denah_rs->kolom;
            int col = idx_ruangan_pasien % denah_rs->kolom;
            int ruangan_pasien;
            int indeks_pasien_diantrian;
            searchPasienInRuangan(*denah_rs, dp, current_pasien, &ruangan_pasien, &indeks_pasien_diantrian);
            indeks_pasien_diantrian--;
            int id_pasien_dihapus;
            deleteAtLinkedListInt(&denah_rs->grid[row][col].pasien, indeks_pasien_diantrian, &id_pasien_dihapus);
            deletePasien(dp, idx);
            *status_login = FALSE;
            strcpy(current_user->username, "");
            strcpy(current_user->role, "");

            printf("Nyawa habis! Anda dikeluarkan dari rumah sakit.");
        }
    }
    else
    {
        printf("Pilihan nomor tidak tersedia!");
    }
}

void minumPenawar(DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int idx = searchPasien(dp, current_user->username);

    if (idx == -1)
    {
        printf("Pasien tidak ditemukan.\n");
        return;
    }
    Pasien *pasien = &dp->pasien[idx];
    ListObat *inventory = &pasien->inventory;
    Stack *perut = &pasien->perut;

    if (isStackEmpty(perut))
    {
        printf("Perut kosong!! Belum ada obat yang dimakan\n");
    }
    else
    {
        Obat obat = pop(perut);
        insertLastListObat(inventory, &obat);
        if (pasien->nyawa < 3)
        {
            pasien->nyawa++;
        }
        printf("Uwekkk!!! %s keluar dan kembali ke inventory\n", obat.nama);
        printf("Sisa nyawa: ");
        printNyawa(pasien->nyawa);
    }
}

void pulangDok(Denah *d, MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
{
    if (!*status_login)
    {
        printf("Maaf, Anda belum login!\n");
        return;
    }

    if (strcmp(current_user->role, "pasien") != 0)
    {
        printf("Maaf, Anda tidak memiliki akses ke fitur ini!\n");
        return;
    }

    int indeks_pasien = searchPasien(dp, current_user->username);
    if (indeks_pasien == IDX_UNDEFF)
    {
        printf("Data pasien pengguna tidak ditemukan!\n");
        return;
    }

    Pasien *current_pasien = &dp->pasien[indeks_pasien];

    int idx_ruangan_pasien = idxRuanganPasien(d, current_pasien);
    if (idx_ruangan_pasien == IDX_UNDEFF)
    {
        printf("Anda bukan pasien terdepan dalam antrian! Anda tidak memiliki akses pada fitur ini.\n");
        return;
    }

    if ((strlen(current_pasien->riwayat_penyakit) == 0) || (lengthStack(&current_pasien->perut) == 0 && current_pasien->inventory.jumlah == 0))
    {
        printf("\nKamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    printf("\nDokter sedang memeriksa keadaanmu... \n\n");

    if (current_pasien->inventory.jumlah > 0)
    {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }

    int indeks_penyakit = searchPenyakitByNama(dpy, current_pasien->riwayat_penyakit);
    int indeks_penyakit_map = searchIndeksPenyakitdiMap(m, dpy->data[indeks_penyakit].id_penyakit);

    ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;
    int length = lengthStack(&current_pasien->perut);

    boolean cocok = TRUE;
    Stack copy_perut;
    createStack(&copy_perut);
    copyStack(&current_pasien->perut, &copy_perut);

    ListObat list_minum;
    createListObat(&list_minum);

    for (int i = length - 1; i >= 0; i--)
    {
        Obat obat = pop(&copy_perut);
        insertLastListObat(&list_minum, &obat);
        if (strlen(obat.nama) == 0)
        {
            cocok = FALSE;
        }
        if (obat.id != list_minum.data[i].id)
        {
            cocok = FALSE;
        }
    }

    if (cocok && length > 0)
    {
        int row = idx_ruangan_pasien / d->kolom;
        int col = idx_ruangan_pasien % d->kolom;
        d->grid[row][col].dokter->aura++;
        dequeue(&d->grid[row][col].pasien);
        printf("\nSelamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
        nimonsLove();
        return;
    }

    printf("Maaf, tapi kamu masih belum bisa pulang!\n");
    printf("\nUrutan peminuman obat yang diharapkan:\n");
    printListObat(list_obat_dokter);

    printf("\nUrutan obat yang kamu minum:\n");
    if (isStackEmpty(&current_pasien->perut))
    {
        printf("-");
    }
    else
    {
        for (int i = 0; i < list_minum.jumlah; i++)
        {
            printf("%d. %s\n", i + 1, list_minum.data[i].nama);
        }
    }

    printf("\n\nSilahkan kunjungi dokter untuk meminta penawar yang sesuai !\n");

    freeListObat(&list_minum);
    freeStack(&copy_perut);
    freeStack(&current_pasien->perut);
    freeListObat(&current_pasien->inventory);
    freeRiwayatPenyakit(current_pasien);
}