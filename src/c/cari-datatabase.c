/* File : search_data.c */
/* Berisi fungsi pencarian data pengguna, pasien, dan dokter */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* Helper */
/* I.S. db_pengguna terurut berdasarkan ID, arr_length adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index pengguna jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array pengguna berdasarkan ID */
int binarySearchIDUser(DatabasePengguna *db_pengguna, int arr_length, int target)
{
    int left = 0;
    int rigth = arr_length - 1;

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
    return IDX_UNDEFF;
}

/* Helper */
/* Mencari index pasien berdasarkan ID dengan binary search */
/* I.S. db_pasien terurut berdasarkan ID, arr_length adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index pasien jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array pasien berdasarkan ID */
int binarySearchIdPasien(DatabasePasien *db_pasien, int arr_length, int target)
{
    int left = 0;
    int rigth = arr_length - 1;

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
    return IDX_UNDEFF;
}

/* Helper */
/* Mencari index dokter berdasarkan ID dengan binary search */
/* I.S. db_dokter terurut berdasarkan ID, arr_length adalah jumlah data, target adalah ID yang dicari */
/* F.S. Mengembalikan index dokter jika ditemukan, -1 jika tidak ditemukan */
/* Proses : Melakukan binary search pada array dokter berdasarkan ID */
int binarySearchIdDokter(DatabaseDokter *db_dokter, int arr_length, int target)
{
    int left = 0;
    int rigth = arr_length - 1;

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
    return IDX_UNDEFF;
}

/* *** Helper: Fungsi sorting pasien ascending berdasarkan username untuk penyakit tertentu *** */

/* I.S. database_sementara berisi pasien tidak terurut */
/* F.S. database_sementara terurut ascending berdasarkan username pasien */
/* Mengurutkan pasien pada database sementara ascending berdasarkan username */
void sortingPenyakitAss(DatabasePasien *database_sementara)
{
    for (int i = 0; i < database_sementara->jumlah - 1; i++)
    {
        for (int j = 0; j < database_sementara->jumlah - i - 1; j++)
        {
            if (strcmp(database_sementara->pasien[j].data->username,
                       database_sementara->pasien[j + 1].data->username) > 0)
            {
                // Tukar
                Pasien temp = database_sementara->pasien[j];
                database_sementara->pasien[j] = database_sementara->pasien[j + 1];
                database_sementara->pasien[j + 1] = temp;
            }
        }
    }
}

/* I.S. database_sementara berisi pasien tidak terurut */
/* F.S. database_sementara terurut descending berdasarkan username pasien */
/* Mengurutkan pasien pada database sementara descending berdasarkan username */
void sortingPenyakitDes(DatabasePasien *database_sementara)
{
    for (int i = 0; i < database_sementara->jumlah - 1; i++)
    {
        for (int j = 0; j < database_sementara->jumlah - i - 1; j++)
        {
            if (strcmp(database_sementara->pasien[j].data->username,
                       database_sementara->pasien[j + 1].data->username) < 0)
            {
                // Tukar
                Pasien temp = database_sementara->pasien[j];
                database_sementara->pasien[j] = database_sementara->pasien[j + 1];
                database_sementara->pasien[j + 1] = temp;
            }
        }
    }
}

/* I.S. db_pasien dan penyakit terdefinisi */
/* F.S. Mengembalikan TRUE jika ditemukan pasien dengan penyakit yang cocok, FALSE jika tidak */
/* Proses: Melakukan pencarian linear berdasarkan string riwayat_penyakit */
/* Mengembalikan TRUE jika terdapat pasien dengan riwayat penyakit yang sesuai */
boolean pencarianPenyakit(DatabasePasien *db_pasien, char penyakit[])
{
    for (int i = 0; i < db_pasien->jumlah; i++)
    {
        if (strcmp(db_pasien->pasien[i].riwayat_penyakit, penyakit) == 0)
            return TRUE;
    }
    return FALSE;
}

/* I.S. 'database_in' terdefinisi, 'database_out' bisa kosong */
/* F.S. 'database_out' menjadi salinan identik dari 'database_in', termasuk jumlah dan isi dokter */
/* Proses : Menyalin seluruh isi database dokter dari 'database_in' ke 'database_out' */
void copyDatabasePengguna(const DatabasePengguna *database_in, DatabasePengguna *database_out)
{
    database_out->kapasitas = database_in->kapasitas;
    database_out->jumlah = database_in->jumlah;
    database_out->pengguna = (Pengguna *)malloc(sizeof(Pengguna) * database_out->kapasitas);

    for (int i = 0; i < database_in->jumlah; i++)
    {
        database_out->pengguna[i] = database_in->pengguna[i];
    }
}

/* I.S. 'database_in' terdefinisi, 'database_out' bisa kosong */
/* F.S. 'database_out' menjadi salinan identik dari 'database_in', termasuk jumlah dan isi dokter */
/* Proses : Menyalin seluruh isi database dokter dari 'database_in' ke 'database_out' */
void copyDatabaseDokter(const DatabaseDokter *database_in, DatabaseDokter *database_out)
{
    database_out->kapasitas = database_in->kapasitas;
    database_out->jumlah = database_in->jumlah;
    database_out->dokter = (Dokter *)malloc(sizeof(Dokter) * database_out->kapasitas);
    for (int i = 0; i < database_in->jumlah; i++)
    {
        database_out->dokter[i] = database_in->dokter[i];
    }
}

/* Proses: Menyalin isi database pasien dari database_in ke database_out */
/* I.S. database_in terdefinisi, database_out bisa kosong */
/* F.S. database_out menjadi salinan identik dari database_in, termasuk isi dan jumlah pasien */
void copyDatabasePasien(const DatabasePasien *database_in, DatabasePasien *database_out)
{
    database_out->kapasitas = database_in->kapasitas;
    database_out->jumlah = database_in->jumlah;
    database_out->pasien = (Pasien *)malloc(sizeof(Pasien) * database_out->kapasitas);

    for (int i = 0; i < database_in->jumlah; i++)
    {
        database_out->pasien[i] = database_in->pasien[i];
    }
}

/* I.S. db_pengguna terdefinisi dan berisi data pengguna */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id */
/* Mengurutkan DatabasePengguna berdasarkan ID pengguna secara ascending */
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

/* I.S. db_pengguna terdefinisi dan berisi data dokter */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id pada data dokter */
/* Mengurutkan DatabaseDokter berdasarkan ID dokter secara ascending */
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

/* I.S. db_pengguna terdefinisi dan berisi data pasien */
/* F.S. Elemen db_pengguna terurut menaik berdasarkan field id pada data pasien */
/* Mengurutkan DatabasePasien berdasarkan ID pasien secara ascending */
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

/* I.S. current_user sudah login dengan status_login = true dan role "manager" */
/* F.S. Menampilkan data pengguna yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian pengguna */
/* Mencari pengguna berdasarkan ID atau Nama */
void cariUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    if (basis_pencarian < 1 || basis_pencarian > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    if (basis_pencarian < 1 || basis_pencarian > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    // Pencarian berdasarkan ID
    if (basis_pencarian == 1)
    {
        // Memasukkan ID pencarian dari masukan pengguna
        int ID;
        printf(">>> Masukkan nomor ID user: ");
        scanf("%d", &ID);
        printf("\n");

        // Pencarian indeks dari rekaman data dimana ID_cari = ID_aktual
        DatabasePengguna db_pengguna_dummy;
        copyDatabasePengguna(db_pengguna, &db_pengguna_dummy);
        sortingDatabasePengguna(&db_pengguna_dummy);
        int index_cari = binarySearchIDUser(&db_pengguna_dummy, db_pengguna_dummy.jumlah, ID);
        if (index_cari != IDX_UNDEFF)
        {
            printf("+-----+----------------+------------+----------------------+\n");
            printf("| ID  | Nama           | Role       | Penyakit             |\n");
            printf("+-----+----------------+------------+----------------------+\n");
            printf("| %-3d | %-14s | %-10s | ",
                   db_pengguna_dummy.pengguna[index_cari].id,
                   db_pengguna_dummy.pengguna[index_cari].username,
                   db_pengguna_dummy.pengguna[index_cari].role);
            if (strcmp(db_pengguna_dummy.pengguna[index_cari].role, "pasien") == 0)
            {
                int index_pasien = searchPasienByUsername(db_pasien, db_pengguna_dummy.pengguna[index_cari].username);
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
            printf("Tidak ditemukan pengguna dengan ID %d", ID);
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
                int index_pasien = searchPasienByUsername(db_pasien, db_pengguna->pengguna[index_cari].username);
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

/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan data pasien yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian pasien */
/* Mencari pasien berdasarkan ID, Nama, atau Penyakit */
void cariPasien(DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("3. Penyakit\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    if (basis_pencarian < 1 || basis_pencarian > 3)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    if (basis_pencarian < 1 || basis_pencarian > 3)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    if (basis_pencarian == 1)
    {
        int ID;
        printf(">>> Masukkan nomor ID pasien: ");
        scanf("%d", &ID);
        printf("\n");

        DatabasePasien db_pengguna_dummy;
        copyDatabasePasien(db_pasien, &db_pengguna_dummy);
        sortingDatabasePasien(&db_pengguna_dummy);

        int indeks_cari = binarySearchIdPasien(&db_pengguna_dummy, db_pengguna_dummy.jumlah, ID);

        if (indeks_cari != -1)
        {
            printf("Menampilkan pengguna dengan nomor ID %d...\n", ID);
            printf("+-----+----------------+----------------------+\n");
            printf("| ID  | Nama           | Penyakit             |\n");
            printf("+-----+----------------+----------------------+\n");
            printf("| %-3d | %-14s | ", db_pengguna_dummy.pasien[indeks_cari].data->id, db_pengguna_dummy.pasien[indeks_cari].data->username);
            if (strlen(db_pengguna_dummy.pasien[indeks_cari].riwayat_penyakit) == 0)
                printf("%-20s |\n", "-");
            else
                printf("%-20s |\n", db_pengguna_dummy.pasien[indeks_cari].riwayat_penyakit);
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

        int indeks_cari = searchPasienByUsername(db_pasien, nama);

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
                DatabasePasien database_sementara;
                createDatabasePasien(&database_sementara);
                database_sementara.jumlah = db_pasien->jumlah;
                for (int i = 0; i < database_sementara.jumlah; i++)
                {
                    database_sementara.pasien = db_pasien->pasien;
                }
                sortingPenyakitAss(&database_sementara);

                for (int i = 0; i < database_sementara.jumlah; i++)
                {
                    if (strcmp(database_sementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                    {
                        printf("| %-3d | %-14s | %-20s |\n", database_sementara.pasien[i].data->id, database_sementara.pasien[i].data->username,
                               strlen(database_sementara.pasien[i].riwayat_penyakit) ? database_sementara.pasien[i].riwayat_penyakit : "-");
                    }
                }
            }
            else if (basis_pengurutan == 2 && urutan_sort == 2)
            {
                DatabasePasien database_sementara;
                createDatabasePasien(&database_sementara);
                database_sementara.jumlah = db_pasien->jumlah;
                for (int i = 0; i < database_sementara.jumlah; i++)
                {
                    database_sementara.pasien = db_pasien->pasien;
                }

                sortingPenyakitDes(&database_sementara);
                for (int i = 0; i < database_sementara.jumlah; i++)
                {
                    if (strcmp(database_sementara.pasien[i].riwayat_penyakit, penyakit) == 0)
                    {
                        printf("| %-3d | %-14s | %-20s |\n", database_sementara.pasien[i].data->id, database_sementara.pasien[i].data->username,
                               strlen(database_sementara.pasien[i].riwayat_penyakit) ? database_sementara.pasien[i].riwayat_penyakit : "-");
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

/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan data dokter yang ditemukan sesuai kriteria pencarian */
/* Proses : Menerima input kriteria pencarian dan menampilkan hasil pencarian dokter */
/* Mencari dokter berdasarkan ID atau Nama */
void cariDokter(DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int basis_pencarian;
    printf("Cari berdasarkan?\n");
    printf("1. ID\n");
    printf("2. Nama\n");
    printf("\n");
    printf(">>> Pilihan: ");
    scanf("%d", &basis_pencarian);
    printf("\n");

    if (basis_pencarian < 1 || basis_pencarian > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    if (basis_pencarian < 1 || basis_pencarian > 2)
    {
        printf("Masukan tidak valid!\n");
        return;
    }

    // Pencarian berdasarkan ID
    if (basis_pencarian == 1)
    {
        int ID;
        printf(">>> Masukkan nomor ID Dokter: ");
        scanf("%d", &ID);
        printf("\n");

        DatabaseDokter db_pengguna_dummy;
        copyDatabaseDokter(db_dokter, &db_pengguna_dummy);
        sortingDatabaseDokter(&db_pengguna_dummy);
        int indeks_data = binarySearchIdDokter(&db_pengguna_dummy, db_pengguna_dummy.jumlah, ID);

        if (indeks_data != -1)
        {
            printf("Menampilkan Dokter dengan nomor ID %d...\n", ID);
            printf("+-----+----------------+-----------------+\n");
            printf("| ID  | Nama           | Aura   | Biaya  |\n");
            printf("+-----+----------------+-----------------+\n");
            printf("| %-3d | %-14s | %-6d | %-6d |\n", db_pengguna_dummy.dokter[indeks_data].data->id, db_pengguna_dummy.dokter[indeks_data].data->username, db_dokter->dokter[indeks_data].aura, db_dokter->dokter[indeks_data].biaya);
            printf("+-----+----------------+-----------------+\n");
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

        int indeks_cari = searchDokterByUsername(db_dokter, nama);
        if (indeks_cari != IDX_UNDEFF)
        {
            printf("Menampilkan Dokter dengan nama %s... \n", nama);
            printf("+-----+----------------+-----------------+\n");
            printf("| ID  | Nama           | Aura   | Biaya  |\n");
            printf("+-----+----------------+-----------------+\n");
            printf("| %-3d | %-14s | %-6d | %-6d |\n", db_dokter->dokter[indeks_cari].data->id, db_dokter->dokter[indeks_cari].data->username, db_dokter->dokter[indeks_cari].aura, db_dokter->dokter[indeks_cari].biaya);
            printf("+-----+----------------+-----------------+\n");
        }
        else
        {
            printf("Tidak ditemukan Dokter dengan nama %s\n", nama);
        }
    }
}