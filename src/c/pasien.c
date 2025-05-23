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

void tampilkanNyawa(int nyawa)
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
        tampilkanNyawa(pasien->nyawa);
    }
}