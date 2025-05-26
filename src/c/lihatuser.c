#include "adt.h"
#include "function.h"
#include <stdio.h>
#include <string.h>

int bandingkanNama(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (*a >= '0' && *a <= '9' && *b >= '0' && *b <= '9')
        {
            int num1 = 0;
            int num2 = 0;

            while (*a >= '0' && *a <= '9')
            {
                num1 = num1 * 10 + (*a - '0');
                a++;
            }

            while (*b >= '0' && *b <= '9')
            {
                num2 = num2 * 10 + (*b - '0');
                b++;
            }

            if (num1 != num2)
            {
                return num1 - num2;
            }
        }
        else
        {
            if (*a != *b)
            {
                if (*a > *b)
                {
                    return 1;
                }
                else
                {
                    return -1;
                }
            }

            a++;
            b++;
        }
    }

    return *a - *b;
}

void swap(Pengguna *a, Pengguna *b)
{
    Pengguna temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void swapDokter(Dokter *a, Dokter *b)
{
    Dokter temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void sort(Pengguna arr[], int n, int mode, int ascending)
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
                hasil = arr[j].id - arr[j + 1].id;
            }
            else
            {
                hasil = bandingkanNama(arr[j].username, arr[j + 1].username);
            }

            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
            {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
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

void deskripsiSort(int mode, int order, const char *tipe)
{
    printf("\nMenampilkan %s dengan ", tipe);

    if (mode == 1)
    {
        printf("ID terurut ");
    }
    else
    {
        printf("nama terurut ");
    }

    if (order == 1)
    {
        printf("ascending...\n");
    }
    else
    {
        printf("descending...\n");
    }
}

void lihatUser(DatabasePengguna *db, DatabasePasien *dp)
{
    int mode;
    int order;
    int i;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    Pengguna temp[MAX_USER];

    for (i = 0; i < db->jumlah; i++)
    {
        temp[i] = db->pengguna[i];
    }

    sort(temp, db->jumlah, mode, order == 1);
    deskripsiSort(mode, order, "semua pengguna");

    printf("ID  | Nama       | Role       | Penyakit\n");
    printf("---------------------------------------------\n");

    for (i = 0; i < db->jumlah; i++)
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
            int found = searchPasien(dp, temp[i].username);
            if (strlen(dp->pasien[found].riwayat_penyakit) == 0)
            {
                printf("-\n");
            }
            else
            {
                printf("%s\n", dp->pasien[found].riwayat_penyakit);
            }
        }
    }
}

void lihatPasien(DatabasePengguna *db, DatabasePasien *dp, Pengguna current_user)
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
    for (i = 0; i < db->jumlah; i++)
    {
        if (strcmp(db->pengguna[i].role, "pasien") == 0)
            temp[count++] = db->pengguna[i];
    }

    sort(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "pasien");

    printf("ID  | Nama       | Penyakit\n");
    printf("-------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-3d | %-10s | ",
               temp[i].id,
               temp[i].username);
        int found = searchPasien(dp, temp[i].username);
        if (strlen(dp->pasien[found].riwayat_penyakit) == 0)
        {
            printf("-\n");
        }
        else
        {
            printf("%s\n", dp->pasien[found].riwayat_penyakit);
        }
    }
}

void lihatDokter(DatabaseDokter *dd, Pengguna current_user)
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

    Dokter temp[MAX_USER];
    for (i = 0; i < dd->jumlah; i++)
    {
        temp[count++] = dd->dokter[i];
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
