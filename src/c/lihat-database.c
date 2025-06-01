/* File : print_data.d */
/* Berisi fungsi untuk menampilkan data pengguna, pasien, dokter, dan seluruh antrian */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* Membandingkan dua string nama dengan memperhatikan angka di dalamnya */
/* I.S. a dan b adalah string nama */
/* F.S. Mengembalikan nilai perbandingan secara lexikografis dan numerik */
/* Proses: Membandingkan karakter per karakter, menganggap angka sebagai nilai numerik */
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
                    return IDX_UNDEFF;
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

/* I.S. a dan b menunjuk ke elemen Dokter yang valid */
/* F.S. Isi kedua elemen Dokter tersebut bertukar */
/* Menukar posisi dua elemen Dokter yang ditunjuk oleh pointer a dan b */
void swapDokter(Dokter *a, Dokter *b)
{
    Dokter temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

/* I.S. a dan b menunjuk ke data pengguna yang valid */
/* F.S. Nilai a dan b bertukar tempat */
/* Menukar nilai antara pointer a dan b */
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

/* I.S. arr terdefinisi dengan n elemen valid */
/* F.S. arr terurut sesuai dengan mode dan arah pengurutan yang dipilih */
/* Mengurutkan array arr yang berisi Dokter sebanyak n elemen */
/* mode = 1 untuk mengurutkan berdasarkan ID */
/* mode != 1 untuk mengurutkan berdasarkan nama (username) */
/* ascending = 1 untuk urutan menaik, 0 untuk urutan menurun */
void sortDokter(Dokter arr[], int n, int mode, int ascending)
{
    int i, j, hasil;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (mode == 1)
                hasil = arr[j].data->id - arr[j + 1].data->id;
            else if (mode == 2)
                hasil = bandingkanNama(arr[j].data->username, arr[j + 1].data->username);
            else if (mode == 3) // aura
                hasil = arr[j].aura - arr[j + 1].aura;
            else //biaya
                hasil = arr[j].biaya - arr[j + 1].biaya;
            if ((ascending && hasil > 0) || (!ascending && hasil < 0))
                swapDokter(&arr[j], &arr[j + 1]);
        }
    }
}

/* I.S. mode dan order diberikan, tipe string menjelaskan tipe data yang disort */
/* F.S. Menampilkan informasi proses sorting ke stdout */
/* Proses: Menampilkan mode sorting (ID/nama) dan urutan (ascending/descending) */
/* Menampilkan deskripsi sorting berdasarkan mode dan order */
void deskripsiSort(int mode, int order, const char *tipe)
{
    printf("\nMenampilkan %s dengan ", tipe);

    if (mode == 1)
    {
        printf("ID terurut ");
    }
    else if (mode == 2)
    {
        printf("nama terurut ");
    }
    else if (mode == 3)
    {
        printf("aura terurut ");
    }
    else
    {
        printf("biaya terurut ");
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

/* Menampilkan semua pengguna di database */

/* I.S. current_user sudah login dengan status_login = true */
/*      current_user memiliki role "manager" */
/* F.S. Menampilkan seluruh pengguna yang tersimpan, termasuk ID, Nama, Role, dan Riwayat Penyakit (jika role = pasien) */
/* Proses : Menampilkan data pengguna yang ada di database */
/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
void lihatUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int mode;
    int order;
    int i;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    if (mode < 1 || mode > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    if (order < 1 || order > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    Pengguna temp[MAX_USER];

    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        temp[i] = db_pengguna->pengguna[i];
    }

    sort(temp, db_pengguna->jumlah, mode, order == 1);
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
            int found = searchPasienByUsername(db_pasien, temp[i].username);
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

/* Menampilkan semua pengguna dengan role pasien */

/*          Data dapat diurutkan berdasarkan ID atau Nama secara ASC atau DESC */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan ID, Nama, dan Riwayat Penyakit untuk semua pasien */
/* Proses : Menampilkan data pasien yang ada di database */
void lihatPasien(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
    scanf("%d", &mode);

    if (mode < 1 || mode > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    if (order < 1 || order > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    Pengguna temp[MAX_USER];
    for (i = 0; i < db_pengguna->jumlah; i++)
    {
        if (strcmp(db_pengguna->pengguna[i].role, "pasien") == 0)
            temp[count++] = db_pengguna->pengguna[i];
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
        int found = searchPasienByUsername(db_pasien, temp[i].username);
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

/* Menampilkan semua dokter di database */

/*          Data dapat diurutkan berdasarkan ID, Nama, atau Aura secara ASC atau DESC */
/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan ID, Nama, dan Aura setiap dokter */
/* Proses : Menampilkan data dokter yang ada di database */
void lihatDokter(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int mode;
    int order;
    int i;
    int count = 0;

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n3. Aura\n4. Biaya\n.>>> Pilihan: ");
    scanf("%d", &mode);

    if (mode < 1 || mode > 4)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    printf("Urutan sort?\n1. ASC (A-Z)\n2. DESC (Z-A)\n>>> Pilihan: ");
    scanf("%d", &order);

    if (order < 1 || order > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    Dokter temp[MAX_USER];
    for (i = 0; i < db_dokter->jumlah; i++)
    {
        temp[count++] = db_dokter->dokter[i];
    }

    sortDokter(temp, count, mode, order == 1);
    deskripsiSort(mode, order, "dokter");

    printf("ID  | Nama     | Aura | Biaya\n");
    printf("-----------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-3d | %-8s | %-4d | %-4d\n", temp[i].data->id, temp[i].data->username, temp[i].aura, temp[i].biaya);
    }
}