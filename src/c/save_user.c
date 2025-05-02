#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void SaveUser(databasePengguna *users)
{
    FILE *file = fopen("file/user.csv", "w");
    if (file == NULL)
    {
        printf("Gagal membuka file user.csv untuk penulisan.\n");
        return;
    }

    fprintf(file, "id,username,password,role,riwayat_penyakit,suhu_tubuh,tekanan_darah_sistolik,tekanan_darah_diastolik,detak_jantung,saturasi_oksigen,kadar_gula_darah,berat_badan,tinggi_badan,kadar_kolesterol,kadar_kolestrol_ldl,trombosit\n");

    for (int i = 0; i < users->jumlah; i++)
    {
        Pengguna *u = &users->data[i];

        fprintf(file, "%d,%s,%s,%s,%s,%f,%d,%d,%d,%d,%d,%f,%d,%d,%d,%d\n",
                u->id,
                u->username,
                u->password,
                u->role,
                u->riwayat_penyakit,
                u->suhu_tubuh,
                u->tekanan_darah_sistolik,
                u->tekanan_darah_diastolik,
                u->detak_jantung,
                u->saturasi_oksigen,
                u->kadar_gula_darah,
                u->berat_badan,
                u->tinggi_badan,
                u->kadar_kolesterol,
                u->kadar_kolestrol_ldl,
                u->trombosit);
    }

    fclose(file);
}
