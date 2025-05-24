#include "adt.h"
#include "boolean.h"
#include "function.h"
#include <stdio.h>
#include <string.h>

void antrianSaya(Denah *d, Pengguna *current_user) {
    int id_user = current_user->id;
    boolean ditemukan = FALSE;

    for (int i = 0; i < d->baris; i++) {
        for (int j = 0; j < d->kolom; j++) {
            Queue *antrian = &d->grid[i][j].antrian;
            int posisi = indexofQueue(antrian, id_user);

            if (posisi != IDX_UNDEFF) {
                ditemukan = TRUE;

                printf("Status antrian Anda:\n");
                
                if (d->grid[i][j].dokter != NULL) {
                    printf("Dokter: %s\n", d->grid[i][j].dokter->username);
                } else {
                    printf("Dokter: -\n");
                }

                printf("Ruangan: %c%d\n", 'A' + i, j + 1);
                printf("Posisi antrian: %d dari %d\n", posisi + 1, antrian->size);
                return;
            }
        }
    }

    if (!ditemukan) {
        printf("Anda belum terdaftar dalam antrian check-up!\n");
        printf("Silakan daftar terlebih dahulu dengan command DAFTAR_CHECKUP.\n");
    }
}
