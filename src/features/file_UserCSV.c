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

void loadUser(char *nama_folder_buka, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, DatabaseDokter *db_dokter, Manager *manager)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_buka);
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        printf("File user.csv tidak ditemukan.\n");
        return;
    }

    char buffer[1024];
    fgets(buffer, sizeof(buffer), file); // skip header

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
            if (c == ';' || c == '\n' || c == '\0') // <-- PEMISAH DIPERBARUI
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

                            createListObat(&pas.inventory);
                            createStack(&pas.perut);
                            pas.nyawa = 3;
                        }
                        if (substring == 5)
                            strcpy(pas.riwayat_penyakit, temp);
                        else if (substring == 6)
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
                        {
                            pas.trombosit = atoi(temp);
                        }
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

        addNewUser(db_pengguna, p);

        if (strcmp(p.role, "pasien") == 0)
        {
            adb_dokterNewPasien(db_pasien, pas);
        }
        else if (strcmp(p.role, "dokter") == 0)
        {
            addNewDokter(db_dokter, p);
        }
        else if (strcmp(p.role, "manager") == 0)
        {
            manager->data = p;
        }
    }

    fclose(file);
}

void saveUser(DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, const char *nama_folder_tutup)
{
    char path[100];
    snprintf(path, sizeof(path), "%s/user.csv", nama_folder_tutup);
    FILE *file = fopen(path, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv.\n");
        return;
    }

    fprintf(file, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;trombosit\n");

    int idx_pasien = 0;

    for (int i = 0; i < db_pengguna->jumlah; i++)
    {
        fprintf(file, "%d;%s;%s;%s", db_pengguna->pengguna[i].id, db_pengguna->pengguna[i].username, db_pengguna->pengguna[i].password, db_pengguna->pengguna[i].role);

        if (strcmp(db_pengguna->pengguna[i].role, "pasien") == 0)
        {
            Pasien pasien = db_pasien->pasien[idx_pasien];
            fprintf(file, ";%s;%f;%d;%d;%d;%f;%d;%f;%d;%d;%d\n",
                    pasien.riwayat_penyakit,
                    pasien.suhu_tubuh,
                    pasien.tekanan_darah_sistolik,
                    pasien.tekanan_darah_diastolik,
                    pasien.detak_jantung,
                    pasien.saturasi_oksigen,
                    pasien.kadar_gula_darah,
                    pasien.berat_badan,
                    pasien.tinggi_badan,
                    pasien.kadar_kolesterol,
                    pasien.trombosit);
            idx_pasien++;
        }
        else
        {
            fprintf(file, ";;;;;;;;;;;\n");
        }
    }
    printf("Berhasil menyimpan data di folder data %s!\n", nama_folder_tutup);

    fclose(file);
}
