#include "function.h"
#include "adt.h"
#include "Boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void muatUserCSV(DatabasePengguna *db, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Gagal membuka %s\n", filename);
        exit(1);
    }

    db->jumlah = 0;
    db->kapasitas = MAX_CAPACITY;
    db->pengguna = malloc(sizeof(Pengguna) * db->kapasitas);

    char line[512];
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {
        Pengguna user = {0};
        char *token = strtok(line, ",");
        if (token) user.id = atoi(token);

        token = strtok(NULL, ",");
        if (token) strcpy(user.username, token);

        token = strtok(NULL, ",");
        if (token) strcpy(user.password, token);

        token = strtok(NULL, ",");
        if (token) strcpy(user.role, token);

        token = strtok(NULL, ",");
        if (token) strcpy(user.riwayat_penyakit, token);

        db->pengguna[db->jumlah++] = user;
    }

    fclose(fp);
}

void muatDokterDariUser(DatabasePengguna *dbUser, DatabaseDokter *dbDok) {
    dbDok->jumlah = 0;
    dbDok->kapasitas = MAX_CAPACITY;
    dbDok->dokter = malloc(sizeof(Dokter) * dbDok->kapasitas);

    for (int i = 0; i < dbUser->jumlah; i++) {
        if (strcmp(dbUser->pengguna[i].role, "dokter") == 0) {
            dbDok->dokter[dbDok->jumlah].data = &dbUser->pengguna[i];
            dbDok->dokter[dbDok->jumlah].ruang = -1;
            dbDok->jumlah++;
        }
    }
}

void muatDenahDariConfig(const char *filename, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Gagal membuka file konfigurasi.\n");
        exit(1);
    }

    fscanf(fp, "%d %d", &d->baris, &d->kolom);
    fscanf(fp, "%d", &d->kapasitas_ruangan);

    int total = d->baris * d->kolom;

    d->grid = malloc(sizeof(Ruangan *) * d->baris);
    for (int i = 0; i < d->baris; i++) {
        d->grid[i] = malloc(sizeof(Ruangan) * d->kolom);
    }

    char line[256];
    fgets(line, sizeof(line), fp);

    for (int i = 0; i < total; i++) {
        int x = i / d->kolom;
        int y = i % d->kolom;

        d->grid[x][y].dokter = NULL;
        d->grid[x][y].jumlah_pasien = 0;

        if (fgets(line, sizeof(line), fp) == NULL) {
            printf("Baris data untuk ruangan ke-%d hilang!\n", i + 1);
            break;
        }

        char *token = strtok(line, " \n");
        if (!token) continue;

        int dokterId = atoi(token);
        if (dokterId != 0) {
            for (int j = 0; j < dbDok->jumlah; j++) {
                if (dbDok->dokter[j].data->id == dokterId) {
                    d->grid[x][y].dokter = dbDok->dokter[j].data;
                    dbDok->dokter[j].ruang = i;
                    break;
                }
            }
        }

        int count = 0;
        token = strtok(NULL, " \n");
        while (token && count < d->kapasitas_ruangan) {
            int pasienId = atoi(token);
            d->grid[x][y].id_pasien[count++] = pasienId;
            token = strtok(NULL, " \n");
        }
        d->grid[x][y].jumlah_pasien = count;
    }

    fclose(fp);
}

void lihatDenah(Denah d) {
    printf("\n     ");
    for (int j = 0; j < d.kolom; j++) {
        printf(" %d    ", j + 1);
    }
    printf("\n");
    printf("   +");
    for (int j = 0; j < d.kolom; j++) printf("-----+");
    for (int i = 0; i < d.baris; i++) {
        printf("\n %c |", 'A' + i);
        for (int j = 0; j < d.kolom; j++) {
            printf(" %c%d  |", 'A' + i, j + 1);
        }
        printf("\n   +");
        for (int j = 0; j < d.kolom; j++) printf("-----+");
    }
    printf("\n");
}

void lihatDetailRuangan(Denah d, DatabasePengguna db, const char *kode) {
    int row = kode[0] - 'A';
    int col = atoi(&kode[1]) - 1;

    if (row >= d.baris || col >= d.kolom) {
        printf("Kode ruangan tidak valid.\n");
        return;
    }

    Ruangan r = d.grid[row][col];

    printf("\n--- Detail Ruangan %s ---\n", kode);
    printf("Kapasitas  : %d\n", d.kapasitas_ruangan);
    if (r.dokter != NULL) {
        printf("Dokter     : Dr. %s\n", r.dokter->username);
    }
    else {
        printf("Dokter     : -\n");
    }

    printf("Pasien di dalam ruangan:\n");
    if (r.jumlah_pasien == 0) {
        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
    }
    else {
        for (int i = 0; i < r.jumlah_pasien; i++) {
            int id = r.id_pasien[i];
            for (int j = 0; j < db.jumlah; j++) {
                if (db.pengguna[j].id == id) {
                    printf("  %d. %s\n", i + 1, db.pengguna[j].username);
                    break;
                }
            }
        }
    }
    printf("------------------------------\n\n");
}