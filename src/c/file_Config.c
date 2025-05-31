/* File : file_Config.h */
/* Berisi fungsi yang memproses data yang dimuat di file config.txt */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

/* Helper */
/* Menghasilkan angka yang tercantum di Config */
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

/* I.S. file config.txt tersedia dan berisi konfigurasi denah rumah sakit */
/* F.S. Denah terisi sesuai dengan informasi dari file */
/* Proses: Membaca file config.txt dan mengisi struktur Denah berdasarkan isi file */
void loadConfig(const char *folderPath, Denah *d, DatabaseDokter *dbDok, DatabasePengguna *dbUser, DatabasePasien *dbPasien, DatabaseObat *dbObat, MapObatPenyakit *m, DatabasePenyakit *dpy)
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
        d->grid[x][y].pasien.size = 0;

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
        d->grid[x][y].pasien.size = count;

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
        d->grid[x][y].antrian.size = count;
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
            int count = 0;
            int indeks_pasien;
            while (line[idx] != '0' && count < MAX_CAPACITY)
            {
                if (idx == 0)
                {
                    int id_pasien = ambilAngka(line, &idx);
                    indeks_pasien = searchPasienById(dbPasien, id_pasien);
                }
                else
                {
                    int id_obat = ambilAngka(line, &idx);
                    if (id_obat == 0)
                        break;

                    Obat obat = getObatById(dbObat, id_obat);
                    insertLastListObat(&dbPasien->pasien[indeks_pasien].inventory, &obat);

                    count++;
                }
                idx++;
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
            int count = 0;

            int indeks_pasien = searchPasienById(dbPasien, id_pasien);

            if (indeks_pasien == IDX_UNDEFF)
            {
                printf("Pasien dengan ID %d tidak ditemukan", id_pasien);
            }
            else
            {
                Pasien *current_pasien = &dbPasien->pasien[indeks_pasien];

                // Memproses obat yang diminum pasien
                Stack s_obat_diminum;
                createStack(&s_obat_diminum);
                while (line[idx] != '\0' && count < MAX_CAPACITY)
                {
                    int obatId = ambilAngka(line, &idx);
                    if (obatId == 0)
                        break;

                    int indeks_obat = searchObat(dbObat, obatId);
                    if (indeks_obat == IDX_UNDEFF)
                    {
                        printf("Obat dengan ID %d tidak ditemukan.\n", obatId);
                    }
                    else
                    {
                        Obat obat_diminum = dbObat->data[indeks_obat];
                        push(&s_obat_diminum, obat_diminum);
                    }
                }
                reverseStack(&s_obat_diminum);
                copyStack(s_obat_diminum, &dbPasien->pasien[indeks_pasien].perut);
                reverseStack(&s_obat_diminum);

                int id_penyakit = searchPenyakitByNama(dpy, current_pasien->riwayat_penyakit);
                int idx_penyakit_pasien = searchIndeksPenyakitdiMap(m, id_penyakit);

                ListObat obat_dokter = m->data[idx_penyakit_pasien].list_obat;
                Stack s_inventory;
                createStack(&s_inventory);
                listToStack(&obat_dokter, &s_inventory);

                int kesalahan = compareStack(&s_obat_diminum, &s_inventory);

                current_pasien->nyawa -= kesalahan;
                if (dbPasien->pasien[indeks_pasien].nyawa <= 0)
                {
                    printf("Pasien dengan ID %d tidak memiliki nyawa yang cukup! Pasien dikeluarkan dari rumah sakit.\n", current_pasien->data->id);
                    deletePasien(d, dbUser, dbPasien, current_pasien, indeks_pasien);
                }
            }
        }
    }

    fclose(fp);
}

/* I.S. Struktur Denah terdefinisi dan berisi informasi konfigurasi */
/* F.S. File config.txt berisi representasi konfigurasi dari Denah */
/* Proses: Menulis informasi dari Denah ke dalam file config.txt */
void saveConfig(Denah *d, DatabasePasien *dbPasien, char *nama_folder_tutup)
{
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/config.txt", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp, "%d %d\n", d->baris, d->kolom);
    fprintf(fp, "%d %d\n", d->kapasitas_ruangan, d->kapasitas_antrian);

    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            if (d->grid[i][j].dokter != NULL)
            {
                fprintf(fp, "%d ", d->grid[i][j].dokter->data->id);
                if (isQueueEmpty(&d->grid[i][j].pasien) && isQueueEmpty(&d->grid[i][j].antrian))
                {
                    fprintf(fp, "0");
                }
                else if (isQueueEmpty(&d->grid[i][j].pasien))
                {
                    fprintf(fp, "0 ");
                }
                else
                {
                    if (!isQueueEmpty(&d->grid[i][j].pasien))
                    {
                        for (int k = 0; k < d->grid[i][j].pasien.size; k++)
                        {
                            int id_pasien = dequeue(&d->grid[i][j].pasien);
                            fprintf(fp, "%d ", id_pasien);
                        }
                    }
                    if (!isQueueEmpty(&d->grid[i][j].antrian))
                    {
                        for (int k = 0; k < d->grid[i][j].antrian.size; k++)
                        {
                            int id_pasien = dequeue(&d->grid[i][j].antrian);
                            fprintf(fp, "%d ", id_pasien);
                        }
                    }
                }
            }
            else
            {
                fprintf(fp, "0 ");
            }

            fprintf(fp, "\n");
        }
    }

    int count_inventory_terisi = 0;
    int count_minum_obat = 0;
    for (int i = 0; i < dbPasien->jumlah; i++)
    {
        if (!isListObatEmpty(&dbPasien->pasien[i].inventory))
        {
            count_inventory_terisi++;
        }

        if (!isStackEmpty(&dbPasien->pasien[i].perut))
        {
            count_minum_obat++;
        }
    }

    fprintf(fp, "%d\n", count_inventory_terisi);
    if (count_inventory_terisi > 0)
    {
        for (int i = 0; i < dbPasien->jumlah; i++)
        {
            if (!isListObatEmpty(&dbPasien->pasien[i].inventory))
            {
                fprintf(fp, "%d ", dbPasien->pasien[i].data->id);
                for (int j = 0; j < dbPasien->pasien[i].inventory.jumlah; j++)
                {
                    fprintf(fp, "%d ", dbPasien->pasien[i].inventory.data[j].id);
                }
                fprintf(fp, "\n");
            }
        }
    }

    fprintf(fp, "%d\n", count_minum_obat);
    if (count_minum_obat > 0)
    {
        for (int i = 0; i < dbPasien->jumlah; i++)
        {
            if (!isStackEmpty(&dbPasien->pasien[i].perut))
            {
                fprintf(fp, "%d ", dbPasien->pasien[i].data->id);

                ListObat list_obat_pasien;
                createListObat(&list_obat_pasien);

                Stack s_copy;
                createStack(&s_copy);
                copyStack(dbPasien->pasien[i].perut, &s_copy);
                reverseStack(&s_copy);
                stacktoList(&s_copy, &list_obat_pasien);

                for (int j = 0; j < list_obat_pasien.jumlah; j++)
                {
                    fprintf(fp, "%d ", list_obat_pasien.data[j].id);
                }
                fprintf(fp, "\n");
            }
        }
    }

    fclose(fp);
}