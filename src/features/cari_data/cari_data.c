#include "cari_data.h"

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

            int indeks_cari = binarySearchIDPasien(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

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

            if (searchPasienByPenyakit(db_pasien, penyakit))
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
            int indexData = binarySearchDokter(&db_penggunaDummy, db_penggunaDummy.jumlah, ID);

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