#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

boolean doesFolderExist(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file)
    {
        fclose(file);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager)
{
    char path[MAX_CAPACITY];
    char nama_file[10];
    strcpy(nama_file, "user.csv");
    snprintf(path, sizeof(path), "%s/%s", nama_folder_buka, nama_file);

    if (!doesFolderExist(path))
    {
        printf("\nFolder %s tidak ditemukan.\n", nama_folder_buka);
        return;
    }

    printf("\nLoading...\n\n");

    FILE *file = fopen(path, "r");
    char buffer[MAX_CAPACITY];
    fgets(buffer, sizeof(buffer), file);

    while (fgets(buffer, sizeof(buffer), file))
    {
        Pengguna p;
        memset(&p, 0, sizeof(Pengguna));

        int substring = 1, j = 0;
        char temp[MAX_CAPACITY];
        Pasien pas;
        int is_pasien = 0;

        for (int k = 0;; k++)
        {
            char c = buffer[k];
            if (c == ',' || c == '\n' || c == '\0')
            {
                temp[j] = '\0';

                if (substring == 1)
                    p.id = atoi(temp);
                else if (substring == 2)
                    strcpy(p.username, temp);
                else if (substring == 3)
                    strcpy(p.password, temp);
                else if (substring == 4)
                    strcpy(p.role, temp);
                else if (substring == 5)
                    strcpy(p.riwayat_penyakit, temp);
                else
                {
                    if (strcmp(p.role, "pasien") == 0)
                    {
                        if (!is_pasien)
                        {
                            memset(&pas, 0, sizeof(Pasien));
                            pas.data = malloc(sizeof(Pengguna));
                            *(pas.data) = p;
                            is_pasien = 1;
                        }
                        if (substring == 6)
                            pas.suhu_tubuh = atof(temp);
                        else if (substring == 7)
                            pas.tekanan_darah_sistolik = atoi(temp);
                        else if (substring == 8)
                            pas.tekanan_darah_diastolik = atoi(temp);
                        else if (substring == 9)
                            pas.detak_jantung = atoi(temp);
                        else if (substring == 10)
                            pas.saturasi_oksigen = atof(temp);
                        else if (substring == 11)
                            pas.kadar_gula_darah = atoi(temp);
                        else if (substring == 12)
                            pas.berat_badan = atof(temp);
                        else if (substring == 13)
                            pas.tinggi_badan = atoi(temp);
                        else if (substring == 14)
                            pas.kadar_kolesterol = atoi(temp);
                        else if (substring == 15)
                            pas.kadar_kolestrol_ldl = atoi(temp);
                        else if (substring == 16)
                            pas.trombosit = atoi(temp);
                    }
                }
                substring++;
                j = 0;

                if (c == '\0' || c == '\n')
                    break;
            }
            else
            {
                temp[j++] = c;
            }
        }

        addNewUser(db, p);

        if (strcmp(p.role, "pasien") == 0)
        {
            addNewPasien(dp, pas);
        }
        else if (strcmp(p.role, "dokter") == 0)
        {
            Dokter dok;
            dok.data = malloc(sizeof(Pengguna));
            *(dok.data) = p;
            addNewDokter(dd, dok);
        }
        else if (strcmp(p.role, "manager") == 0)
        {
            manager->data = p;
        }
    }
    printf("Selamat datang kembali di Rumah Sakit Nimons!\n");

    fclose(file);
}

void saveUser(DatabasePengguna *db, DatabasePasien *dp)
{
    char nama_folder_tutup[MAX_CAPACITY];
    printf("Masukkan nama folder: ");
    scanf("%s", nama_folder_tutup);

    char path[MAX_CAPACITY];
    char nama_file[10];
    strcpy(nama_file, "user.csv");
    snprintf(path, sizeof(path), "%s/%s", nama_folder_tutup, nama_file);

    printf("Saving...");

    if (!doesFolderExist(path))
    {
        printf("Membuat folder data %s...\n", nama_folder_tutup);
        return;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv.\n");
        return;
    }

    fprintf(file, "id,username,password,role,riwayat_penyakit,suhu_tubuh,tekanan_darah_sistolik,tekanan_darah_diastolik,detak_jantung,saturasi_oksigen,kadar_gula_darah,berat_badan,tinggi_badan,kadar_kolesterol,kadar_kolestrol_ldl,trombosit\n");

    int idx_pasien = 0;
    int idx_doktor = 0;

    for (int i = 0; i < db->jumlah; i++)
    {
        fprintf(file, "%d,%s,%s,%s,%s", db->pengguna[i].id, db->pengguna[i].username, db->pengguna[i].password, db->pengguna[i].role, db->pengguna[i].riwayat_penyakit);

        if (strcmp(db->pengguna[i].role, "pasien") == 0)
        {
            Pasien pasien = dp->pasien[idx_pasien];
            fprintf(file, ",%f,%d,%d,%d,%f,%d,%f,%d,%d,%d\n",
                    pasien.suhu_tubuh,
                    pasien.tekanan_darah_sistolik,
                    pasien.tekanan_darah_diastolik,
                    pasien.detak_jantung,
                    pasien.saturasi_oksigen,
                    pasien.kadar_gula_darah,
                    pasien.berat_badan,
                    pasien.tinggi_badan,
                    pasien.kadar_kolesterol,
                    pasien.kadar_kolestrol_ldl,
                    pasien.trombosit);
            idx_pasien++;
        }
        else
        {
            fprintf(file, ", , , , , , , , , , \n");
        }
    }
    printf("Berhasil menyimpan data di folder data %s!", nama_folder_tutup);

    fclose(file);
}