#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "function.h"

void saveConfig(Denah *d, DatabasePasien *dbPasien, char *nama_folder_tutup){
    char filename[100];
    snprintf(filename, sizeof(filename), "%s/config.txt", nama_folder_tutup);
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Gagal membuka file %s untuk ditulis.\n", filename);
        return;
    }

    fprintf(fp, "%d %d\n", d->baris, d->kolom) ;
    fprintf(fp, "%d %d\n", d->kapasitas_ruangan, d->kapasitas_antrian) ;
    for(int i = 0 ; i < d->baris ; i++){
        for(int j = 0 ; j < d->kolom ; j++){
            if(d->grid[i][j].dokter == NULL && d->grid[i][j].jumlah_pasien <= 0){
                printf("0\n") ;
            }
            else if(d->grid[i][j].jumlah_pasien <= 0){
                printf("%d ", d->grid[i][j].dokter->id);
            }
        }
    }

    fclose(fp) ;

}