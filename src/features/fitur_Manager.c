#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt/boolean/boolean.h"
#include "adt/list_User/list_User.h"
#include "adt/list_Pasien/list_Pasien.h"
#include "adt/list_Dokter/list_Dokter.h"
#include "adt/list_Penyakit/list_Penyakit.h"
#include "list_Inventory/list_Inventory.h"
#include "adt/map_PenyakitObat/map_PenyakitObat.h"
#include "adt/stack_Obat/stack_Obat.h"
#include "adt/queue_Pasien/queue_Pasien.h"
#include "adt/matrix_Denah/matrix_Denah.h"
#include "adt/struct_Manager/struct_Manager.h"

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

    sort(temp, count, mode, order == 1);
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

    printf("Sort berdasarkan?\n1. ID\n2. Nama\n>>> Pilihan: ");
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

int binarySearchIDUser(DatabasePengguna *db_pengguna, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_pengguna->pengguna[mid].id == target)
        {
            return mid;
        }
        else if (db_pengguna->pengguna[mid].id < target)
        {
            left = mid + 1;
        }
        else if (db_pengguna->pengguna[mid].id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIdb_pasienasien(DatabasePasien *db_pasien, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_pasien->pasien[mid].data->id == target)
        {
            return mid;
        }
        else if (db_pasien->pasien[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (db_pasien->pasien[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIdb_dokterokter(DatabaseDokter *db_dokter, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db_dokter->dokter[mid].data->id == target)
        {
            return mid;
        }
        else if (db_dokter->dokter[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (db_dokter->dokter[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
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

boolean pencarianPenyakit(DatabasePasien *db_pasien, char penyakit[])
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

void copyDatabasePengguna(const DatabasePengguna *asal, DatabasePengguna *tujuan)
{
    tujuan->kapasitas = asal->kapasitas;
    tujuan->jumlah = asal->jumlah;
    tujuan->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * tujuan->kapasitas);

    for (int i = 0; i < asal->jumlah; i++)
    {
        tujuan->pengguna[i] = asal->pengguna[i];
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

void sortingDatabasePengguna(DatabasePengguna *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->pengguna[j].id > db_pengguna->pengguna[j + 1].id)
            {
                Pengguna temp = db_pengguna->pengguna[j];
                db_pengguna->pengguna[j] = db_pengguna->pengguna[j + 1];
                db_pengguna->pengguna[j + 1] = temp;
            }
        }
    }
}

void sortingDatabaseDokter(DatabaseDokter *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->dokter[j].data->id > db_pengguna->dokter[j + 1].data->id)
            {
                Dokter temp = db_pengguna->dokter[j];
                db_pengguna->dokter[j] = db_pengguna->dokter[j + 1];
                db_pengguna->dokter[j + 1] = temp;
            }
        }
    }
}

void sortingDatabasePasien(DatabasePasien *db_pengguna)
{
    for (int i = 0; i < db_pengguna->jumlah - 1; i++)
    {
        for (int j = 0; j < db_pengguna->jumlah - i - 1; j++)
        {
            if (db_pengguna->pasien[j].data->id > db_pengguna->pasien[j + 1].data->id)
            {
                Pasien temp = db_pengguna->pasien[j];
                db_pengguna->pasien[j] = db_pengguna->pasien[j + 1];
                db_pengguna->pasien[j + 1] = temp;
            }
        }
    }
}

void cariUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *currentUser, boolean *status_login)
{
    validasiAkses(currentUser, status_login, "manager");

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    // Pencarian berdasarkan ID
    if (basis_pencarian == 1)
    {
        // Memasukkan ID pencarian dari masukan pengguna
        int ID;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &ID);
        printf("\n");

        // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
        int index_cari = binarySearchIDUser(db_pengguna, db_pengguna->jumlah, ID);

        // Kondisi ketika rekaman dimana ID_cari = ID_aktual
        if (index_cari != -1)
        {
            DatabasePengguna db_penggunaDummy;
            copyDatabasePengguna(db_pengguna, &db_penggunaDummy);
            sortingDatabasePengguna(&db_penggunaDummy);

            int index_cari = binarySearchIDUser(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

            if (index_cari != -1)
            {
                printf("+-----+----------------+------------+----------------------+\n");
                printf("| ID  | Nama           | Role       | Penyakit             |\n");
                printf("+-----+----------------+------------+----------------------+\n");
                printf("| %-3d | %-14s | %-10s | ",
                       db_penggunaDummy.pengguna[index_cari].id,
                       db_penggunaDummy.pengguna[index_cari].username,
                       db_penggunaDummy.pengguna[index_cari].role);
                if (strcmp(db_penggunaDummy.pengguna[index_cari].role, "pasien") == 0)
                {
                    int index_pasien = searchPasien(db_pasien, db_penggunaDummy.pengguna[index_cari].username);
                    if (strlen(db_pasien->pasien[index_pasien].riwayat_penyakit) == 0)
                    {
                        printf("%-20s |\n", "-");
                    }
                    else
                    {
                        printf("%-20s |\n", db_pasien->pasien[index_pasien].riwayat_penyakit);
                    }
                }
                else
                {
                    printf("%-20s |\n", "-");
                }
                printf("+-----+----------------+------------+----------------------+\n");
            }
            else
            {
                printf("-\n");
            }
        }
        // Kondisi ketika tidak ditemukan rekaman dimana ID_cari = ID_aktual
        else
        {
            printf("Tidak ditemukan pengguna dengan nama %d", ID);
        }
    }
    // Pencarian berdasarkan Nama
    else if (basis_pencarian == 2)
    {
        // Pemasukan nama yang ingin dicari dari pengguna
        printf("Masukkan nama Pengguna: ");
        char nama[100];
        scanf("%s", nama);

        // Pencarian menggunakan algoritma sekuensial
        int index_cari = caseInsensitiveChecker(&db_pengguna, nama);

        // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
        if (index_cari != -1)
        {
            printf("Menampilkan pengguna dengan nama... %s\n", nama);
            printf("ID  | Nama           | Role       | Penyakit\n");
            printf("----------------------------------------------\n");
            printf("%d   | %s          | %s    | ", db_pengguna->pengguna[index_cari].id, db_pengguna->pengguna[index_cari].username, db_pengguna->pengguna[index_cari].role);
            if (strcmp(db_pengguna->pengguna[index_cari].role, "pasien") == 0)
            {
                int index_pasien = searchPasien(db_pasien, db_pengguna->pengguna[index_cari].username);
                if (strlen(db_pasien->pasien[index_pasien].riwayat_penyakit) == 0)
                {
                    printf("-\n");
                }
                else
                {
                    printf("%s\n", db_pasien->pasien[index_pasien].riwayat_penyakit);
                }
            }
            else
            {
                printf("-\n");
            }
        }
        // Kondisi ketika tidak ada rekaman dimana nama_cari = nama_rekaman
        else
        {
            printf("Tidak ditemukan pengguna dengan nama %s\n", nama);
        }
    }
}

void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user)
{
    if (strcmp(current_user->role, "manager") == 0)
    {
        int basis_pencarian;
        printf("Cari berdasarkan?\n");
        printf("1. ID\n");
        printf("2. Nama\n");
        printf("3. Penyakit\n");
        printf("\n");
        printf(">>> Pilihan: ");
        scanf("%d", &basis_pencarian);
        printf("\n");

        if (basis_pencarian == 1)
        {
            int ID;
            printf(">>> Masukkan nomor ID pasien: ");
            scanf("%d", &ID);
            printf("\n");

            DatabasePasien db_penggunaDummy;
            copyDatabasePasien(db_pasien, &db_penggunaDummy);
            sortingDatabasePasien(&db_penggunaDummy);

            int indeks_cari = binarySearchIdb_pasienasien(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

            if (indeks_cari != -1)
            {
                printf("Menampilkan pengguna dengan nomor ID %d...\n", ID);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | ", db_penggunaDummy.pasien[indeks_cari].data->id, db_penggunaDummy.pasien[indeks_cari].data->username);
                if (strlen(db_penggunaDummy.pasien[indeks_cari].riwayat_penyakit) == 0)
                    printf("%-20s |\n", "-");
                else
                    printf("%-20s |\n", db_penggunaDummy.pasien[indeks_cari].riwayat_penyakit);
                printf("+-----+----------------+----------------------+\n");
            }
            else
            {
                printf("Tidak ditemukan pasien dengan nomor ID %d\n", ID);
            }
        }
        else if (basis_pencarian == 2)
        {
            printf("Masukkan nama Pengguna: ");
            char nama[100];
            scanf("%s", nama);

            int indeks_cari = searchPasien(db_pasien, nama);

            if (indeks_cari != -1)
            {
                printf("Menampilkan pasien dengan nama %s ... \n", nama);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | ", db_pasien->pasien[indeks_cari].data->id, db_pasien->pasien[indeks_cari].data->username);
                if (strlen(db_pasien->pasien[indeks_cari].riwayat_penyakit) == 0)
                    printf("%-20s |\n", "-");
                else
                    printf("%-20s |\n", db_pasien->pasien[indeks_cari].riwayat_penyakit);
                printf("+-----+----------------+----------------------+\n");
            }
            else
            {
                printf("Tidak ditemukan pasien dengan nama %s\n", nama);
            }
        }
        else if (basis_pencarian == 3)
        {
            char penyakit[100];
            printf(">>> Masukkan nama penyakit: ");
            getchar();
            fgets(penyakit, sizeof(penyakit), stdin);
            penyakit[strcspn(penyakit, "\n")] = '\0';

            if (pencarianPenyakit(db_pasien, penyakit))
            {
                int basis_pengurutan, urutan_sort;
                printf("Urutkan berdasarkan?\n");
                printf("1. ID\n");
                printf("2. Nama\n");
                printf("\n>>> Pilihan: ");
                scanf("%d", &basis_pengurutan);
                printf("\n");

                printf("Urutan sort?\n");
                printf("1. ASC (A-Z)\n");
                printf("2. DESC (Z-A)\n");
                printf("\n>>> Pilihan: ");
                scanf("%d", &urutan_sort);
                printf("\n");

                printf("Menampilkan pasien dengan penyakit %s...\n", penyakit);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");

                if (basis_pengurutan == 1 && urutan_sort == 1)
                {
                    for (int i = 0; i < db_pasien->jumlah; i++)
                    {
                        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("| %-3d | %-14s | %-20s |\n", db_pasien->pasien[i].data->id, db_pasien->pasien[i].data->username,
                                   strlen(db_pasien->pasien[i].riwayat_penyakit) ? db_pasien->pasien[i].riwayat_penyakit : "-");
                        }
                    }
                }
                else if (basis_pengurutan == 1 && urutan_sort == 2)
                {
                    for (int i = db_pasien->jumlah - 1; i >= 0; i--)
                    {
                        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("| %-3d | %-14s | %-20s |\n", db_pasien->pasien[i].data->id, db_pasien->pasien[i].data->username,
                                   strlen(db_pasien->pasien[i].riwayat_penyakit) ? db_pasien->pasien[i].riwayat_penyakit : "-");
                        }
                    }
                }
                else if (basis_pengurutan == 2 && urutan_sort == 1)
                {
                    DatabasePasien databaseSementara;
                    createDatabasePasien(&databaseSementara);
                    databaseSementara.jumlah = db_pasien->jumlah;
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        databaseSementara.pasien = db_pasien->pasien;
                    }
                    sortingPenyakitAss(&databaseSementara);

                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        if (strcmp(databaseSementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("| %-3d | %-14s | %-20s |\n", databaseSementara.pasien[i].data->id, databaseSementara.pasien[i].data->username,
                                   strlen(databaseSementara.pasien[i].riwayat_penyakit) ? databaseSementara.pasien[i].riwayat_penyakit : "-");
                        }
                    }
                }
                else if (basis_pengurutan == 2 && urutan_sort == 2)
                {
                    DatabasePasien databaseSementara;
                    createDatabasePasien(&databaseSementara);
                    databaseSementara.jumlah = db_pasien->jumlah;
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        databaseSementara.pasien = db_pasien->pasien;
                    }

                    sortingPenyakitDes(&databaseSementara);
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        if (strcmp(databaseSementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("| %-3d | %-14s | %-20s |\n", databaseSementara.pasien[i].data->id, databaseSementara.pasien[i].data->username,
                                   strlen(databaseSementara.pasien[i].riwayat_penyakit) ? databaseSementara.pasien[i].riwayat_penyakit : "-");
                        }
                    }
                }

                printf("+-----+----------------+----------------------+\n");
            }
            else
            {
                printf("Tidak ada pasien dengan penyakit %s!\n", penyakit);
            }
        }
    }
    else
    {
        printf("MAAF, ANDA TIDAK PUNYA AKSES!\n");
    }
}

void cariDokter(DatabaseDokter *db_dokter, Pengguna *currentUser)
{
    if (strcmp(currentUser->role, "manager") == 0)
    {
        int basis_pencarian;
        printf("Cari berdasarkan?\n");
        printf("1. ID\n");
        printf("2. Nama\n");
        printf("\n");
        printf(">>> Pilihan: ");
        scanf("%d", &basis_pencarian);
        printf("\n");

        // Pencarian berdasarkan ID
        if (basis_pencarian == 1)
        {
            int ID;
            printf(">>> Masukkan nomor ID Dokter: ");
            scanf("%d", &ID);
            printf("\n");

            DatabaseDokter db_penggunaDummy;
            copyDatabaseDokter(db_dokter, &db_penggunaDummy);
            sortingDatabaseDokter(&db_penggunaDummy);
            int indexData = binarySearchIdb_dokterokter(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

            if (indexData != -1)
            {
                printf("Menampilkan Dokter dengan nomor ID %d...\n", ID);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | %-20s |\n", db_penggunaDummy.dokter[indexData].data->id, db_penggunaDummy.dokter[indexData].data->username, "-");
                printf("+-----+----------------+----------------------+\n");
            }
            else
            {
                printf("Tidak ditemukan Dokter dengan nomor ID %d\n", ID);
            }
        }
        // Pencarian berdasarkan Nama
        else if (basis_pencarian == 2)
        {
            printf("Masukkan nama Dokter: ");
            char nama[100];
            scanf("%s", nama);

            int indexCari = -1;
            for (int i = 0; i < db_dokter->jumlah; i++)
            {
                if (strcmp(nama, db_dokter->dokter[i].data->username) == 0)
                {
                    indexCari = i;
                    break;
                }
            }

            if (indexCari != -1)
            {
                printf("Menampilkan Dokter dengan nama %s... \n", nama);
                printf("+-----+----------------+----------------------+\n");
                printf("| ID  | Nama           | Penyakit             |\n");
                printf("+-----+----------------+----------------------+\n");
                printf("| %-3d | %-14s | %-20s |\n", db_dokter->dokter[indexCari].data->id, db_dokter->dokter[indexCari].data->username, "-");
                printf("+-----+----------------+----------------------+\n");
            }
            else
            {
                printf("Tidak ditemukan Dokter dengan nama %s\n", nama);
            }
        }
    }
    else
    {
        printf("MAAF, ANDA TIDAK PUNYA AKSES!\n");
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

void assignDokter(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");

    char username[MAX_CAPACITY];
    char ruanganStr[10];

    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan : ");
    scanf("%s", ruanganStr);

    printf("\n");

    int row = ruanganStr[0] - 'A';
    int col = atoi(&ruanganStr[1]) - 1;

    if (row < 0 || row >= d->baris || col < 0 || col >= d->kolom)
    {
        printf("Ruangan tidak valid!\n");
        return;
    }

    int indeks_dokter = searchDokterByUsername(db_dokter, username);
    if (indeks_dokter == IDX_UNDEFF)
    {
        printf("Tidak ada dokter dengan username %s!\n", username);
        return;
    }

    if (ruanganDokter(db_dokter, indeks_dokter) != -1)
    {
        printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganDokterStr(d, db_dokter, indeks_dokter));
        if (isRuanganDitempatiDokterLain(d, row, col, username))
        {
            printf("Ruangan %s juga sudah ditempati dokter %s!\n", ruanganStr, dokterDiRuangan(d, row, col));
        }
    }
    else
    {
        if (!isRuanganKosong(d, row, col))
        {
            printf("Dokter %s sudah menempati ruangan %s!\n", dokterDiRuangan(d, row, col), ruanganStr);
            printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
        }
        else
        {
            d->grid[row][col].dokter = &db_dokter->dokter[indeks_dokter];
            db_dokter->dokter[indeks_dokter].ruang = row * d->kolom + col;
            printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruanganStr);
        }
    }
}

void tambahDokter(DatabasePengguna *db_pengguna, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    validasiAkses(current_user, status_login, "manager");
    char username[MAX_CAPACITY];
    char password[MAX_CAPACITY];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    int found = caseInsensitiveChecker(&db_pengguna, username);
    if (found != -1)
    {
        printf("Mohon maaf, Anda tidak dapat menambahkan Dokter dengan username %s karena username telah digunakan!\n", username);
    }
    else
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));
        p.id = lastIdxUser(db_pengguna) + 1;
        strcpy(p.username, username);
        strcpy(p.password, password);
        strcpy(p.role, "dokter");
        addNewUser(db_pengguna, p);

        addNewDokter(db_dokter, p);
        printf("\nDokter %s berhasil ditambahkan!\n", username);
    }
}