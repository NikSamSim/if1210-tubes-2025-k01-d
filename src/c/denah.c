#include "function.h"
#include "adt.h"
#include "Boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void muatDenahDariConfig(const char *filename, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Gagal membuka file konfigurasi.\n");
        exit(1);
    }

    fscanf(fp, "%d %d", &d->baris, &d->kolom);
    fscanf(fp, "%d", &d->kapasitas_ruangan);

    int total = d->baris * d->kolom;

    d->grid = malloc(sizeof(Ruangan *) * d->baris);
    for (int i = 0; i < d->baris; i++)
    {
        d->grid[i] = malloc(sizeof(Ruangan) * d->kolom);
    }

    char line[256];
    fgets(line, sizeof(line), fp);

    for (int i = 0; i < total; i++)
    {
        int x = i / d->kolom;
        int y = i % d->kolom;

        d->grid[x][y].dokter = NULL;
        d->grid[x][y].jumlah_pasien = 0;

        if (fgets(line, sizeof(line), fp) == NULL)
        {
            printf("Baris data untuk ruangan ke-%d hilang!\n", i + 1);
            break;
        }

        char *token = strtok(line, " \n");
        if (!token)
            continue;

        int dokterId = atoi(token);
        if (dokterId != 0)
        {
            for (int j = 0; j < dbDok->jumlah; j++)
            {
                if (dbDok->dokter[j].data->id == dokterId)
                {
                    d->grid[x][y].dokter = dbDok->dokter[j].data;
                    dbDok->dokter[j].ruang = i;
                    break;
                }
            }
        }

        int count = 0;
        token = strtok(NULL, " \n");
        while (token && count < d->kapasitas_ruangan)
        {
            int pasienId = atoi(token);
            d->grid[x][y].id_pasien[count++] = pasienId;
            token = strtok(NULL, " \n");
        }
        d->grid[x][y].jumlah_pasien = count;
    }

    fclose(fp);
}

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

void lihatDetailRuangan(Denah d, DatabasePengguna db, const char *kode, boolean *status_login)
{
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
        if (r.dokter != NULL && r.dokter->id != 0)
        {
            printf("Dokter     : Dr. %s\n", r.dokter->username);
        }
        else
        {
            printf("Dokter     : -\n");
        }

        printf("Pasien di dalam ruangan:\n");
        if (r.jumlah_pasien == 0 || r.id_pasien[0] == 0)
        {
            printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
        }
        else
        {
            for (int i = 0; i < r.jumlah_pasien; i++)
            {
                int id = r.id_pasien[i];
                for (int j = 0; j < db.jumlah; j++)
                {
                    if (db.pengguna[j].id == id)
                    {
                        printf("  %d. %s\n", i + 1, db.pengguna[j].username);
                        break;
                    }
                }
            }
        }
    }
    printf("------------------------------------------------------------\n");
}