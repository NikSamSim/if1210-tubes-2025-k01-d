// NOTES: RAPIHIN TABEL!!!!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

int binarySearchIDUser(DatabasePengguna *db, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (db->pengguna[mid].id == target)
        {
            return mid;
        }
        else if (db->pengguna[mid].id < target)
        {
            left = mid + 1;
        }
        else if (db->pengguna[mid].id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIDPasien(DatabasePasien *dp, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (dp->pasien[mid].data->id == target)
        {
            return mid;
        }
        else if (dp->pasien[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (dp->pasien[mid].data->id > target)
        {
            rigth = mid - 1;
        }
    }
    return -1;
}

int binarySearchIdDokter(DatabaseDokter *dd, int lengthArr, int target)
{
    int left = 0;
    int rigth = lengthArr - 1;

    while (left <= rigth)
    {
        int mid = left + (rigth - left) / 2;

        if (dd->dokter[mid].data->id == target)
        {
            return mid;
        }
        else if (dd->dokter[mid].data->id < target)
        {
            left = mid + 1;
        }
        else if (dd->dokter[mid].data->id > target)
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

boolean pencarianPenyakit(DatabasePasien *dp, char penyakit[])
{
    for (int i = 0; i < dp->jumlah; i++)
    {
        if (strcmp(dp->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

void cariUser(DatabasePengguna *db, DatabasePasien *dp, Pengguna *currentUser)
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
            // Memasukkan ID pencarian dari masukan pengguna
            int ID;
            printf(">>> Masukkan nomor ID user: ");
            scanf("%d", &ID);
            printf("\n");

            // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
            int index_cari = binarySearchIDUser(db, db->jumlah, ID);

            // Kondisi ketika rekaman dimana ID_cari = ID_aktual
            if (index_cari != -1)
            {
                printf("ID  | %-14s | %-10s | %-20s\n", "Nama", "Role", "Penyakit");
                printf("---------------------------------------------------------------\n");
                printf("%-3d | %-14s | %-10s | ", db->pengguna[index_cari].id, db->pengguna[index_cari].username, db->pengguna[index_cari].role);
                if (strcmp(db->pengguna[index_cari].role, "pasien") == 0)
                {
                    int index_pasien = searchPasien(dp, db->pengguna[index_cari].username);
                    if (strlen(dp->pasien[index_pasien].riwayat_penyakit) == 0)
                    {
                        printf("-\n");
                    }
                    else
                    {
                        printf("%s\n", dp->pasien[index_pasien].riwayat_penyakit);
                    }
                }
                else
                {
                    printf("-\n");
                }
            }
            // Kondisi ketika tidak ditemukan rekaman dimana ID_cari = ID_aktual
            else
            {
                printf("Tidak ditemukan pengguna dengan nomor ID %d\n", ID);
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
            int index_cari = caseInsensitiveChecker(&db, nama);

            // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
            if (index_cari != -1)
            {
                printf("Menampilkan pengguna dengan nama... %s\n", nama);
                printf("ID  | Nama           | Role       | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d   | %s          | %s    | ", db->pengguna[index_cari].id, db->pengguna[index_cari].username, db->pengguna[index_cari].role);
                if (strcmp(db->pengguna[index_cari].role, "pasien") == 0)
                {
                    int index_pasien = searchPasien(dp, db->pengguna[index_cari].username);
                    if (strlen(dp->pasien[index_pasien].riwayat_penyakit) == 0)
                    {
                        printf("-\n");
                    }
                    else
                    {
                        printf("%s\n", dp->pasien[index_pasien].riwayat_penyakit);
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
    else
    {
        printf("MAAF, ANDA TIDAK PUNYA AKSES!\n");
    }
}

void cariPasien(DatabasePasien *dp, Pengguna *current_user)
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

        // Pencarian berdasarkan ID
        if (basis_pencarian == 1)
        {
            // Memasukkan ID pencarian dari masukan pengguna
            int ID;
            printf(">>> Masukkan nomor ID pasien: ");
            scanf("%d", &ID);
            printf("\n");

            // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
            int indeks_cari = binarySearchIDPasien(dp, dp->jumlah, ID);
            // Kondisi ketika rekaman dimana ID_cari = ID_aktual
            if (indeks_cari != -1)
            {
                printf("Menampilkan pengguna dengan nomor ID %d...\n", ID);
                printf("ID  | Nama           | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d   | %s          | ", dp->pasien[indeks_cari].data->id, dp->pasien[indeks_cari].data->username);
                if (strlen(dp->pasien[indeks_cari].riwayat_penyakit) == 0)
                {
                    printf("-\n");
                }
                else
                {
                    printf("%s\n", dp->pasien[indeks_cari].riwayat_penyakit);
                }
            }
            // Kondisi ketika tidak ditemukan rekaman dimana ID_cari = ID_aktual
            else
            {
                printf("Tidak ditemukan pasien dengan nomor ID %d\n", ID);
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
            int indeks_cari = searchPasien(dp, nama);

            // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
            if (indeks_cari != -1)
            {
                printf("Menampilkan pasien dengan nama... %s\n", nama);
                printf("ID  | Nama           | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d   | %s          | ", dp->pasien[indeks_cari].data->id, dp->pasien[indeks_cari].data->username);
                if (strlen(dp->pasien[indeks_cari].riwayat_penyakit) == 0)
                {
                    printf("-\n");
                }
                else
                {
                    printf("%s\n", dp->pasien[indeks_cari].riwayat_penyakit);
                }
            }
            // Kondisi ketika tidak ada rekaman dimana nama_cari = nama_rekaman
            else
            {
                printf("Tidak ditemukan pasien dengan nama %s\n", nama);
            }
        }
        else if (basis_pencarian == 3)
        {
            char penyakit[100];
            printf(">>> Masukkan nama penyakit: ");
            getchar(); // fix penting!
            fgets(penyakit, sizeof(penyakit), stdin);
            penyakit[strcspn(penyakit, "\n")] = '\0'; // hapus newline agar cocok dengan strcmp

            if (pencarianPenyakit(dp, penyakit))
            {
                int basis_pengurutan;
                int urutan_sort;
                printf("Urutkan berdasarkan?\n");
                printf("1. ID\n");
                printf("2. Nama\n");
                printf("\n");
                printf(">>> Pilihan: ");
                scanf("%d", &basis_pengurutan);
                printf("\n");

                printf("Urutan sort ID?\n");
                printf("1. ASC (A-Z)\n");
                printf("2. DESC (Z-A)\n");
                printf("\n");
                printf(">>> Pilihan: ");
                scanf("%d", &urutan_sort);
                printf("\n");

                if (basis_pengurutan == 1 && urutan_sort == 1)
                {
                    printf("Menampilkan pasien dengan penyakit %s dengan ID terurut ascendant...\n", penyakit);
                    printf("ID  | Nama           | Penyakit\n");
                    printf("----------------------------------------------\n");

                    for (int i = 0; i < dp->jumlah; i++)
                    {
                        if (strcmp(dp->pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("%d    | %s          | ", dp->pasien[i].data->id, dp->pasien[i].data->username);
                            if (strlen(dp->pasien[i].riwayat_penyakit) == 0)
                            {
                                printf("-\n");
                            }
                            else
                            {
                                printf("%s\n", dp->pasien[i].riwayat_penyakit);
                            }
                        }
                    }
                }
                else if (basis_pengurutan == 1 && urutan_sort == 2)
                {
                    printf("Menampilkan pasien dengan penyakit %s dengan ID terurut descendant...\n", penyakit);
                    printf("ID  | Nama           | Penyakit\n");
                    printf("----------------------------------------------\n");

                    for (int i = dp->jumlah - 1; i >= 0; i--)
                    {
                        if (strcmp(dp->pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("%d    | %s          | ", dp->pasien[i].data->id, dp->pasien[i].data->username);
                            if (strlen(dp->pasien[i].riwayat_penyakit) == 0)
                            {
                                printf("-\n");
                            }
                            else
                            {
                                printf("%s\n", dp->pasien[i].riwayat_penyakit);
                            }
                        }
                    }
                }
                else if (basis_pengurutan == 2 && urutan_sort == 1)
                {
                    DatabasePasien databaseSementara;
                    createDatabasePasien(&databaseSementara);
                    databaseSementara.jumlah = dp->jumlah;
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        databaseSementara.pasien = dp->pasien;
                    }
                    sortingPenyakitAss(&databaseSementara);

                    printf("Menampilkan pasien dengan penyakit %s dengan nama terurut ascendant...\n", penyakit);
                    printf("ID  | Nama           | Penyakit\n");
                    printf("----------------------------------------------\n");

                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        if (strcmp(databaseSementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("%d    | %s          | ", databaseSementara.pasien[i].data->id, databaseSementara.pasien[i].data->username);
                            if (strlen(dp->pasien[i].riwayat_penyakit) == 0)
                            {
                                printf("-\n");
                            }
                            else
                            {
                                printf("%s\n", dp->pasien[i].riwayat_penyakit);
                            }
                        }
                    }
                }
                else if (basis_pengurutan == 2 && urutan_sort == 2)
                {

                    DatabasePasien databaseSementara;
                    createDatabasePasien(&databaseSementara);
                    databaseSementara.jumlah = dp->jumlah;
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        databaseSementara.pasien = dp->pasien;
                    }

                    sortingPenyakitDes(&databaseSementara);
                    printf("Menampilkan pasien dengan penyakit %s dengan nama terurut descendant...\n", penyakit);
                    printf("ID  | Nama           | Penyakit\n");
                    printf("----------------------------------------------\n");
                    for (int i = 0; i < databaseSementara.jumlah; i++)
                    {
                        if (strcmp(databaseSementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                        {
                            printf("%d    | %s          | ", databaseSementara.pasien[i].data->id, databaseSementara.pasien[i].data->username);
                            if (strlen(dp->pasien[i].riwayat_penyakit) == 0)
                            {
                                printf("-\n");
                            }
                            else
                            {
                                printf("%s\n", dp->pasien[i].riwayat_penyakit);
                            }
                        }
                    }
                }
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

void cariDokter(DatabaseDokter *dd, Pengguna *currentUser)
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
            // Memasukkan ID pencarian dari masukan pengguna
            int ID;
            printf(">>> Masukkan nomor ID Dokter: ");
            scanf("%d", &ID);
            printf("\n");

            // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
            int indexData = binarySearchIdDokter(dd, dd->jumlah, ID);

            // Kondisi ketika rekaman dimana ID_cari = ID_aktual
            if (indexData != -1)
            {
                printf("Menampilkan Dokter dengan nomor ID %d...\n", ID);
                printf("ID  | Nama           | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d   | %s          | -        ", dd->dokter[indexData].data->id, dd->dokter[indexData].data->username);
                printf("\n");
            }
            // Kondisi ketika tidak ditemukan rekaman dimana ID_cari = ID_aktual
            else
            {
                printf("Tidak ditemukan Dokter dengan nomor ID %d\n", ID);
            }
        }
        // Pencarian berdasarkan Nama
        else if (basis_pencarian == 2)
        {
            // Pemasukan nama yang ingin dicari dari pengguna
            printf("Masukkan nama Dokter: ");
            char nama[100];
            scanf("%s", nama);

            // Pencarian menggunakan algoritma sekuensial
            int indexCari = -1;
            for (int i = 0; i < dd->jumlah; i++)
            {
                if (strcmp(nama, dd->dokter[i].data->username) == 0)
                {
                    indexCari = i;
                    break;
                }
            }

            // Kondisi ketika ada rekaman dimana nama_cari = nama_rekaman
            if (indexCari != -1)
            {
                printf("Menampilkan Dokter dengan nama %s... \n", nama);
                printf("ID  | Nama           | Penyakit\n");
                printf("----------------------------------------------\n");
                printf("%d   | %s          | -      \n", dd->dokter[indexCari].data->id, dd->dokter[indexCari].data->username);
                ;
                printf("\n");
            }
            // Kondisi ketika tidak ada rekaman dimana nama_cari = nama_rekaman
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