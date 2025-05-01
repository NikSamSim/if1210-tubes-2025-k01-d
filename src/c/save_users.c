#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void SaveUsersToCSV(const char *filename, DatabasePengguna *users, DatabasePasien *pasiens)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Gagal membuka file %s untuk penulisan.\n", filename);
        return;
    }

    fprintf(file, "id;username;password;role;suhu;sys;dias;hr;spo2;gula;bb;tb;kolesterol;ldl;trombosit\n");

    for (int i = 0; i < users->jumlah; i++)
    {
        Pengguna *u = &users->data[i];
        fprintf(file, "%d;%s;%s;%s", u->id, u->username, u->password, u->role);

        if (strcmp(u->role, "Pasien") == 0)
        {
            for (int j = 0; j < pasiens->jumlah; j++)
            {
                if (pasiens->data[j].p == u)
                {
                    DataKesehatan *k = &pasiens->data[j].kesehatan;
                    fprintf(file, ";%.1f;%d;%d;%d;%d;%.1f;%.1f;%.1f;%.1f;%d;%d",
                            k->suhu_tubuh, k->tekanan_darah_sistolik, k->tekanan_darah_diastolik,
                            k->detak_jantung, k->saturasi_oksigen, k->kadar_gula_darah,
                            k->berat_badan, k->tinggi_badan, k->kadar_kolesterol,
                            k->kadar_kolestrol_ldl, k->trombosit);
                    break;
                }
            }
        }

        fprintf(file, "\n");
    }

    fclose(file);
    printf("Data berhasil disimpan ke %s.\n", filename);
}
