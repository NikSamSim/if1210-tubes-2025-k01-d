#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "adt.h"
#include "functioh.h"

void lihatDenah(Denah d, boolean *status_login)
{
    printf("\n------------- DENAH RUANGAN RUMAH SAKIT NIMONS -------------\n");
    if (*status_login == FALSE)
    {
        printf("--------------------- Login Diperlukan ---------------------\n");
        printf("     LOGIN TERLEBIH DAHULU UNTUK MELIHAT DENAH RUANGAN\n");
        printf("       Gunakan perintah -LOGIN- untuk melakukan login\n");
    }
    else
    {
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
    }
    printf("------------------------------------------------------------\n");
}

void lihatDetailRuangan(Denah d, DatabasePengguna db_pengguna, boolean *status_login)
{
    char kode[10] = "";
    scanf("%s", kode);
    if (*status_login == FALSE)
    {
        printf("\n---------------------- DETAIL RUANGAN ----------------------\n");
        printf("--------------------- Login Diperlukan ---------------------\n");
        printf("     LOGIN TERLEBIH DAHULU UNTUK MELIHAT DETAIL RUANGAN\n");
        printf("       Gunakan perintah -LOGIN- untuk melakukan login\n");
    }
    else
    {
        int row = kode[0] - 'A';
        int col = atoi(&kode[1]) - 1;

        if (row >= d.baris || col >= d.kolom)
        {
            printf("Kode ruangan tidak valid.\n");
            return;
        }

        Ruangan r = d.grid[row][col];
        printf("\n-------------------- DETAIL RUANGAN %s --------------------\n", kode);
        printf("Kapasitas  : %d\n", d.kapasitas_ruangan);
        if (r.dokter != NULL && r.dokter->data->id != 0)
        {
            printf("Dokter     : Dr. %s\n", r.dokter->data->username);
        }
        else
        {
            printf("Dokter     : -\n");
        }

        printf("Pasien di dalam ruangan:\n");
        if (r.pasien.size == 0 || r.pasien.idxHead->infoint == 0)
        {
            printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
        }
        else
        {
            // Menampilkan pasien yang ada di dalam ruangan
            LinkedListInt *curr = r.pasien.idxHead;
            int nomor = 1;
            while (curr != NULL && curr->infoint != 0)
            {
                int id = curr->infoint;
                for (int j = 0; j < db_pengguna.jumlah; j++)
                {
                    if (db_pengguna.pengguna[j].id == id)
                    {
                        printf("  %d. %s\n", nomor, db_pengguna.pengguna[j].username);
                        break;
                    }
                }
                curr = curr->next;
                nomor++;
            }
        }
    }
    printf("------------------------------------------------------------\n");
}
