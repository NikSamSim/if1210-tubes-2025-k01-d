#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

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
                else
                {
                    if (!isQueueEmpty(&d->grid[i][j].pasien))
                    {
                        for (int k = 0; k < d->grid[i][j].jumlah_pasien; k++)
                        {
                            int id_pasien = dequeue(&d->grid[i][j].pasien);
                            fprintf(fp, "%d ", id_pasien);
                        }
                    }
                    if (!isQueueEmpty(&d->grid[i][j].antrian))
                    {
                        for (int k = 0; k < d->grid[i][j].jumlah_antrian; k++)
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

                int banyak_obat = lengthStack(&dbPasien->pasien[i].perut);
                for (int j = 0; j < banyak_obat; j++)
                {
                    Obat o = pop(&dbPasien->pasien[i].perut);
                    insertFirstListObat(&list_obat_pasien, &o);
                }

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