#include "function.h"
#include "adt.h"
#include "Boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ambilAngka(const char *str, int *index)
{
    int result = 0;
    while (str[*index] == ' ' || str[*index] == '\n')
        (*index)++;

    while (str[*index] >= '0' && str[*index] <= '9')
    {
        result = result * 10 + (str[*index] - '0');
        (*index)++;
    }

    return result;
}

void muatDenahDariConfig(const char *folderPath, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser, DatabasePasien *dbPasien, DatabaseObat *dbObat)
{
    char config_file_name[150];
    sprintf(config_file_name, "%s/config.txt", folderPath);

    FILE *fp = fopen(config_file_name, "r");
    if (!fp)
    {
        printf("Gagal membuka file konfigurasi.\n");
        exit(1);
    }

    char line[256];
    int idx;

    fgets(line, sizeof(line), fp);
    idx = 0;
    d->baris = ambilAngka(line, &idx);
    d->kolom = ambilAngka(line, &idx);

    fgets(line, sizeof(line), fp);
    idx = 0;
    d->kapasitas_ruangan = ambilAngka(line, &idx);
    d->kapasitas_antrian = ambilAngka(line, &idx);

    int total = d->baris * d->kolom;

    d->grid = malloc(sizeof(Ruangan *) * d->baris);
    for (int i = 0; i < d->baris; i++)
    {
        d->grid[i] = malloc(sizeof(Ruangan) * d->kolom);
    }

    for (int i = 0; i < total; i++)
    {
        int x = i / d->kolom;
        int y = i % d->kolom;

        d->grid[x][y].dokter = NULL;
        d->grid[x][y].jumlah_pasien = 0;

        createQueue(&d->grid[x][y].antrian);
        createQueue(&d->grid[x][y].pasien);

        if (fgets(line, sizeof(line), fp) == NULL)
        {
            printf("Baris data untuk ruangan ke-%d hilang!\n", i + 1);
            break;
        }

        idx = 0;
        int dokterId = ambilAngka(line, &idx);

        if (dokterId != 0)
        {
            for (int j = 0; j < dbDok->jumlah; j++)
            {
                if (dbDok->dokter[j].data->id == dokterId)
                {
                    d->grid[x][y].dokter = &dbDok->dokter[j];
                    dbDok->dokter[j].ruang = i;
                    break;
                }
            }
        }

        // ambil dalam ruangan
        int count = 0;
        while (count < d->kapasitas_ruangan && line[idx] != '\0')
        {
            int pasienId = ambilAngka(line, &idx);
            if (pasienId == 0)
                break;
            enqueue(&d->grid[x][y].pasien, pasienId);
            count++;
        }
        d->grid[x][y].jumlah_pasien = count;

        // ambil antrian
        count = 0;
        while (count < d->kapasitas_antrian && line[idx] != '\0')
        {
            int antrianId = ambilAngka(line, &idx);
            if (antrianId == 0)
                break;
            enqueue(&d->grid[x][y].antrian, antrianId);
            count++;
        }
        d->grid[x][y].jumlah_antrian = count;
    }

    // Memproses pasien yang punya obat
    int jumlahPasien = 0;
    if (fgets(line, sizeof(line), fp))
    {
        idx = 0;
        jumlahPasien = ambilAngka(line, &idx);
    }

    // Memproses inventory pasien
    for (int i = 0; i < jumlahPasien; i++)
    {
        if (fgets(line, sizeof(line), fp))
        {
            idx = 0;
            int id_pasien = ambilAngka(line, &idx);
            int index_pasien;
            int count = 0;
            for (int j = 0; j < dbPasien->jumlah; j++)
            {
                if (dbPasien->pasien[j].data->id == id_pasien)
                {
                    index_pasien = j;

                    while (line[idx] != '0' && count < MAX_CAPACITY)
                    {
                        int obatID = ambilAngka(line, &idx);
                        if (obatID == 0)
                            break;
                        dbPasien->pasien[index_pasien].inventory.data[count].id = obatID;

                        for (int k = 0; k < dbObat->jumlah; k++)
                        {
                            if (dbObat->data[k].id == obatID)
                            {
                                strcpy(dbPasien->pasien[index_pasien].inventory.data[count].nama, dbObat->data[k].nama);
                            }
                        }
                        count++;
                        dbPasien->pasien[index_pasien].inventory.jumlah++;
                    }
                    break;
                }
            }
        }
    }

    // Memproses jumlah pasien yang sudah sempat memakan obatnya dan obatnya berada di perut pasien
    int jumlahPasienStack = 0;
    if (fgets(line, sizeof(line), fp))
    {
        idx = 0;
        jumlahPasienStack = ambilAngka(line, &idx);
    }

    // Memproses tiap stack perut pasien
    for (int i = 0; i < jumlahPasienStack; i++)
    {
        if (fgets(line, sizeof(line), fp))
        {
            idx = 0;
            int id_pasien = ambilAngka(line, &idx);
            int index_pasien;
            int count = 0;

            for (int j = 0; j < dbPasien->jumlah; j++)
            {
                if (dbPasien->pasien[j].data->id == id_pasien)
                {

                    index_pasien = j;

                    while (line[idx] != '\0' && count < MAX_CAPACITY)
                    {
                        int obatId = ambilAngka(line, &idx);
                        if (obatId == 0)
                            break;

                        for (int k = 0; k < dbObat->jumlah; k++)
                        {
                            if (dbObat->data[k].id == obatId)
                            {
                                Obat obat_diminum = dbObat->data[k];
                                push(&dbPasien->pasien[index_pasien].perut, &obat_diminum);
                            }
                        }

                        count++;
                    }
                    break;
                }
            }
        }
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

void lihatDetailRuangan(Denah d, DatabasePengguna db, boolean *status_login)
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
        if (r.jumlah_pasien == 0 || r.pasien.idxHead->infoint == 0)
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
                for (int j = 0; j < db.jumlah; j++)
                {
                    if (db.pengguna[j].id == id)
                    {
                        printf("  %d. %s\n", nomor, db.pengguna[j].username);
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

void lihatSeluruhAntrian(Denah d, DatabasePengguna db, Pengguna *current_user)
{
    if (strcmp(current_user->role, "manager") != 0)
    {
        printf("\n--------------------- LIHAT SELURUH ANTRIAN ---------------------\n");
        printf("---------------------- ANDA BUKAN MANAGER! ----------------------\n");
    }
    else
    {
        printf("\n-------------------- LIHAT SELURUH ANTRIAN --------------------\n");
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

        for (int i = 0; i < d.baris; i++)
        {
            for (int j = 0; j < d.kolom; j++)
            {
                Ruangan *r = &d.grid[i][j];
                if (r->dokter != NULL)
                {
                    // Label ruangan, misalnya A1
                    printf("\n============ %c%d ============\n", 'A' + i, j + 1);
                    printf("Kapasitas  : %d\n", d.kapasitas_ruangan);
                    printf("Dokter     : %s\n", r->dokter->data->username);

                    // Pasien di dalam ruangan
                    printf("Pasien di dalam ruangan:\n");
                    if (r->jumlah_pasien == 0)
                    {
                        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
                    }
                    else
                    {
                        LinkedListInt *curr = r->pasien.idxHead;
                        int nomor = 1;
                        while (curr != NULL && curr->infoint != 0)
                        {
                            int id = curr->infoint;
                            for (int j = 0; j < db.jumlah; j++)
                            {
                                if (db.pengguna[j].id == id)
                                {
                                    printf("  %d. %s\n", nomor, db.pengguna[j].username);
                                    break;
                                }
                            }
                            curr = curr->next;
                            nomor++;
                        }
                    }

                    // Antrian pasien
                    printf("Pasien di antrian:\n");
                    if (r->jumlah_antrian == 0)
                    {
                        printf("  Tidak ada pasien di antrian saat ini.\n");
                    }
                    else
                    {
                        LinkedListInt *curr = r->antrian.idxHead;
                        int nomor = 1;
                        while (curr != NULL && curr->infoint != 0)
                        {
                            int id = curr->infoint;
                            for (int j = 0; j < db.jumlah; j++)
                            {
                                if (db.pengguna[j].id == id)
                                {
                                    printf("  %d. %s\n", nomor, db.pengguna[j].username);
                                    break;
                                }
                            }
                            curr = curr->next;
                            nomor++;
                        }
                    }
                }
            }
        }
    }
    printf("------------------------------------------------------------\n");
}