#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "adt.h"
#include "function.h"

int doesFolderExist(const char *nama_folder)
{
    DIR *dir = opendir(nama_folder);
    if (dir)
    {
        closedir(dir);
        return 1;
    }
    return 0;
}

void makeFolder(const char *nama_folder)
{
    char perintah[MAX_CAPACITY];
    snprintf(perintah, sizeof(perintah), "mkdir %s", nama_folder);
    system(perintah);
}

void loadUser(char *nama_folder_buka, DatabasePengguna *db, DatabasePasien *dp, DatabaseDokter *dd, Manager *manager)
{
    if (!doesFolderExist(nama_folder_buka))
    {
        printf("Folder '%s' tidak ditemukan.\n", nama_folder_buka);
        return;
    }

    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_buka);
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        printf("File user.csv tidak ditemukan.\n");
        return;
    }

    printf("Loading...\n");

    char buffer[1024];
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
                            pas.kadar_kolesterol_ldl = atoi(temp);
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
    printf("Selamat datang kembali di Rumah Sakit Nimons!");

    fclose(file);
}

void saveUser(DatabasePengguna *db, DatabasePasien *dp)
{
    char nama_folder_tutup[MAX_CAPACITY];
    printf("Masukkan nama folder: ");
    scanf("%s", nama_folder_tutup);

    printf("Saving...\n");

    if (!doesFolderExist(nama_folder_tutup))
    {
        printf("Membuat folder data %s...\n", nama_folder_tutup);
        makeFolder(nama_folder_tutup);
    }

    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_tutup);
    FILE *file = fopen(path, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv.\n");
        return;
    }

    fprintf(file, "id,username,password,role,riwayat_penyakit,suhu_tubuh,tekanan_darah_sistolik,tekanan_darah_diastolik,detak_jantung,saturasi_oksigen,kadar_gula_darah,berat_badan,tinggi_badan,kadar_kolesterol,kadar_kolesterol_ldl,trombosit\n");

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
                    pasien.kadar_kolesterol_ldl,
                    pasien.trombosit);
            idx_pasien++;
        }
        else
        {
            fprintf(file, ", , , , , , , , , , \n");
        }
    }
    printf("Berhasil menyimpan data di folder data %s!\n", nama_folder_tutup);

    fclose(file);
}