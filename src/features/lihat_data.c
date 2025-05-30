#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");
    int mode;
    int order;
    int i;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Pengguna temp[MAX_USER];

    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        temp[i] = db_pengguna->pengguna[i];
    }

    sortUser(temp, db_pengguna->jumlah, mode, order == 1);
    deskripsiSort(mode, order, "semua pengguna");

    printf("ID  | Nama       | Role       | Penyakit\n");
    printf("---------------------------------------------\n");

    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        printf("%-3d | %-10s | %-10s | ",
               temp[i].id,
               temp[i].username,
               temp[i].role);
        if (strcmp(temp[i].role, "pasien") != 0)
        {
            printf("- \n");
        }
        else
        {
            int found = searchPasien(db_pasien, temp[i].username);
            if (strlen(db_pasien->pasien[found].riwayat_penyakit) == 0)
            {
                printf("-\n");
            }
            else
            {
                printf("%s\n", db_pasien->pasien[found].riwayat_penyakit);
            }
        }
    }
}

void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna current_user)
{
    if (strcmp(current_user.role, "manager") != 0)
    {
        printf("Fitur ini hanya dapat diakses oleh Manager.\n");
        return;
    }
    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Pengguna temp[MAX_USER];
    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        if (strcmp(db_pengguna->pengguna[i].role, "pasien") == 0)
            temp[count++] = db_pengguna->pengguna[i];
    }

    sortUser(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "pasien");

    printf("ID  | Nama       | Penyakit\n");
    printf("-------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-3d | %-10s | ",
               temp[i].id,
               temp[i].username);
        int found = searchPasien(db_pasien, temp[i].username);
        if (strlen(db_pasien->pasien[found].riwayat_penyakit) == 0)
        {
            printf("-\n");
        }
        else
        {
            printf("%s\n", db_pasien->pasien[found].riwayat_penyakit);
        }
    }
}

void lihatDokter(DatabaseDokter *db_dokter, Pengguna current_user)
{
    if (strcmp(current_user.role, "manager") != 0)
    {
        printf("Fitur ini hanya dapat diakses oleh Manager.\n");
        return;
    }
    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n3. Aura\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Dokter temp[MAX_USER];
    for (i = 0; i < db_dokter->jumlah; i++)
    {
        temp[count++] = db_dokter->dokter[i];
    }

    sortDokter(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "dokter");

    printf("ID  | Nama     | Aura\n");
    printf("------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-3d | %-8s | %-4d\n", temp[i].data->id, temp[i].data->username, temp[i].aura);
    }
}

void lihatSeluruhAntrian(Denah d, DatabasePengguna db_pengguna, DatabasePasien db_pasien, Pengguna *current_user)
{
    if (strcmp(current_user->role, "manager") != 0)
    {
        printf("\n--------------------- LIHAT SELURUH ANTRIAN ---------------------\n");
        printf("---------------------- ANDA BUKAN MANAGER! ----------------------\n");
    }
    else
    {
        printf("\n-------------------- LIHAT SELURUH ANTRIAN --------------------\n");
        printf("\n     ");
        for (int j = 0; j < d.kolom; j++)
        {
            printf(" %d    ", j + 1);
        }
        printf("\n");
        printf("   +");
        for (int j = 0; j < d.kolom; j++)
            printf("-----+");
        for (int i = 0; i < d.baris; i++)
        {
            printf("\n %c |", 'A' + i);
            for (int j = 0; j < d.kolom; j++)
            {
                printf(" %c%d  |", 'A' + i, j + 1);
            }
            printf("\n   +");
            for (int j = 0; j < d.kolom; j++)
                printf("-----+");
        }
        printf("\n");

        for (int i = 0; i < d.baris; i++)
        {
            for (int j = 0; j < d.kolom; j++)
            {
                Ruangan r = d.grid[i][j];
                if (r.dokter != NULL)
                {
                    // Label ruangan, misalnya A1
                    printf("\n============ %c%d ============\n", 'A' + i, j + 1);
                    printf("Kapasitas  : %d\n", d.kapasitas_ruangan);
                    printf("Dokter     : %s\n", r.dokter->data->username);

                    // Pasien di dalam ruangan
                    printf("Pasien di dalam ruangan:\n");
                    if (r.pasien.size == 0)
                    {
                        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
                    }
                    else
                    {

                        Queue pasien_diruangan;
                        createQueue(&pasien_diruangan);
                        copyQueue(r.pasien, &pasien_diruangan);
                        int posisi = 1;
                        while (!isQueueEmpty(&pasien_diruangan))
                        {
                            int id_pasien = dequeue(&pasien_diruangan);
                            int indeks_pasien = searchPasienById(&db_pasien, id_pasien);
                            if (indeks_pasien == IDX_UNDEFF)
                            {
                                printf("%d. -\n", posisi);
                            }
                            else
                            {
                                printf("%d. %s\n", posisi, db_pasien.pasien[indeks_pasien].data->username);
                            }
                            posisi++;
                        }
                    }

                    // Antrian pasien
                    printf("Pasien di antrian:\n");
                    if (r.antrian.size == 0)
                    {
                        printf("  Tidak ada pasien di antrian saat ini.\n");
                    }
                    else
                    {
                        Queue pasien_diluar;
                        createQueue(&pasien_diluar);
                        copyQueue(r.antrian, &pasien_diluar);
                        int posisi = 1;
                        while (!isQueueEmpty(&pasien_diluar))
                        {
                            int id_pasien = dequeue(&pasien_diluar);
                            int indeks_pasien = searchPasienById(&db_pasien, id_pasien);
                            if (indeks_pasien == IDX_UNDEFF)
                            {
                                printf("%d. -\n", posisi);
                            }
                            else
                            {
                                printf("%d. %s\n", posisi, db_pasien.pasien[indeks_pasien].data->username);
                            }
                            posisi++;
                        }
                    }
                }
            }
        }
    }
    printf("------------------------------------------------------------\n");
}
