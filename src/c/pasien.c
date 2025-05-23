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

void freeDatabasePasien(DatabasePasien *dp)
{
    free(dp->pasien);
    dp->pasien = NULL;
    dp->jumlah = 0;
    dp->kapasitas = 0;
}

void minumObat(DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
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
    List *inventory = &pasien->inventory;
    Stack *perut = &pasien->perut;

    if (inventory->nEff == 0)
    {
        printf("Inventory kosong! Tidak ada obat untuk diminum.\n");
        return;
    }

    printf("\n============ DAFTAR OBAT ============\n");
    for (int i = 0; i < inventory->nEff; i++)
    {
        printf("%d. %s\n", i + 1, inventory->data[i]);
    }

    printf("Pilih obat untuk diminum: ");
    int x;
    scanf("%d", &x);
    x--;
    if (x >= 0 && x < inventory->nEff)
    {
        push(perut, inventory->data[x]);
        printf("GLEKGLEKGLEK... %s berhasil diminum!!!\n", inventory->data[x]);
        deleteAt(inventory, x);
    }
    else
    {
        printf("Pilihan nomor tidak tersedia!");
    }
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
    List *inventory = &pasien->inventory;
    Stack *perut = &pasien->perut;

    if (isStackEmpty(perut))
    {
        printf("Perut kosong!! Belum ada obat yang dimakan\n");
    }
    else
    {
        char obat[MAX_STRING];
        strcpy(obat, pop(perut));
        insertLast(inventory, obat);
        if (pasien->nyawa < 3)
        {
            pasien->nyawa++;
        }
        printf("Uwekkk!!! %s keluar dan kembali ke inventory\n", obat);
        printf("Sisa nyawa: ");
        printNyawa(pasien->nyawa);
    }
}

int cariIdPenyakit(DatabasePenyakit *dpy, const char *nama_penyakit)
{
    for (int i = 0; i < dpy->jumlah; i++)
    {
        if (strcmp(dpy->data[i].nama_penyakit, nama_penyakit) == 0)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

int cariIndeksPenyakitdiMap(MapObatPenyakit *m, int id)
{
    for (int i = 0; i < m->nEff; i++)
    {
        if (m->data[i].id_penyakit == id)
        {
            return i;
        }
    }
    return IDX_UNDEFF;
}

boolean compareObat(Stack *perut, ListObat *list_obat_dokter)
{
    if (perut->idx_top + 1 != list_obat_dokter->jumlah)
    {
        return FALSE;
    }
    int n = list_obat_dokter->jumlah;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(perut->data[i], list_obat_dokter->data[i].nama) != 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

void pulangDok(MapObatPenyakit *m, DatabasePenyakit *dpy, DatabasePasien *dp, Pengguna *current_user, boolean *status_login)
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
        printf("Pasien tidak ditemukan!\n");
        return;
    }

    Pasien *current_pasien = &dp->pasien[indeks_pasien];

    if (strlen(current_pasien->riwayat_penyakit) == 0)
    {
        printf("\nKamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    printf("\nDokter sedang memeriksa keadaanmu... \n\n");

    if (current_pasien->inventory.nEff != 0)
    {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }

    int indeks_penyakit = cariIdPenyakit(dpy, current_pasien->riwayat_penyakit);
    if (indeks_penyakit == IDX_UNDEFF)
    {
        printf("Penyakitmu tidak ditemukan dalam database!\n");
        return;
    }
    int indeks_penyakit_map = cariIndeksPenyakitdiMap(m, dpy->data[indeks_penyakit].id_penyakit);
    if (indeks_penyakit_map == IDX_UNDEFF)
    {
        printf("Data obat untuk penyakit tersebut tidak tersedia!\n");
        return;
    }
    ListObat *list_obat_dokter = &m->data[indeks_penyakit_map].list_obat;

    if (!compareObat(&current_pasien->perut, list_obat_dokter))
    {
        printf("Maaf, tapi kamu masih belum bisa pulang!\n\n");

        printf("Urutan peminuman obat yang diharapkan:\n");
        for (int i = 0; i < list_obat_dokter->jumlah; i++)
        {
            printf("%s", list_obat_dokter->data[i].nama);
            if (i != list_obat_dokter->jumlah - 1)
                printf(" -> ");
        }

        printf("\n\nUrutan obat yang kamu minum:\n");

        if (isStackEmpty(&current_pasien->perut))
        {
            printf("-");
        }
        else
        {
            for (int i = 0; i <= current_pasien->perut.idx_top; i++)
            {
                printf("%s", current_pasien->perut.data[i]);
                if (i != current_pasien->perut.idx_top)
                    printf(" -> ");
            }
        }

        printf("\n\nSilahkan kunjungi dokter untuk meminta penawar yang sesuai !\n");
        return;
    }

    printf("\nSelamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");

    // Perlu reset perut dan inventory ngga?
    freeStack(&current_pasien->perut);
    freeList(&current_pasien->inventory);
    freeRiwayatPenyakit(current_pasien->riwayat_penyakit);
}