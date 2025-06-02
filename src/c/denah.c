/* File: fitur_Denah.c */
/* Berisi fungsi untuk menampilkan denah ruangan rumah sakit Nimons serta detail isi ruangan termasuk dokter dan pasien yang sedang menempatinya */

#include "function.h"
#include "adt.h"
#include "boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* *** Lihat Denah *** */

/* Menampilkan denah rumah sakit dalam bentuk grid berdasarkan ukuran denah */
/* I.S. status_login TRUE/FALSE */
/* F.S. Jika TRUE, menampilkan layout ruangan dengan kode ruangan (contoh: A1, B2, dst)
        Jika FALSE, menampilkan peringatan untuk login terlebih dahulu */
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

/* *** Lihat Detail Ruangan *** */

/* Menampilkan detail informasi ruangan tertentu berdasarkan input kode ruangan */
/* I.S. status_login TRUE/FALSE, user memasukkan kode ruangan seperti A1 atau C3 */
/* F.S. Jika TRUE, tampilkan dokter dan daftar pasien pada ruangan tersebut
        Jika FALSE, tampilkan peringatan login terlebih dahulu */
void lihatDetailRuangan(Denah d, DatabasePengguna db_pengguna, boolean *status_login)
{
    printf("Masukkan nomor ruangan (conth. A1): ");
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
        if (r.pasien.size == 0 || r.pasien.idx_head->infoint == 0)
        {
            printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
        }
        else
        {
            // Menampilkan pasien yang ada di dalam ruangan
            LinkedListInt *curr = r.pasien.idx_head;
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

/* Menampilkan seluruh antrian pasien di setiap ruangan */

/* I.S. current_user memiliki role "manager" */
/* F.S. Menampilkan isi dan antrian semua ruangan, termasuk nama dokter dan pasien yang berada di dalam/antri */
/* Proses : Menampilkan data antrian pasien pada setiap ruangan yang ada */
void lihatSeluruhAntrian(Denah *d, DatabasePengguna *db_pengguna, DatabasePasien *db_pasien, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    printf("\n-------------------- LIHAT SELURUH ANTRIAN --------------------\n");
    printf("\n     ");
    for (int j = 0; j < d->kolom; j++)
    {
        printf(" %d    ", j + 1);
    }
    printf("\n");
    printf("   +");
    for (int j = 0; j < d->kolom; j++)
        printf("-----+");
    for (int i = 0; i < d->baris; i++)
    {
        printf("\n %c |", 'A' + i);
        for (int j = 0; j < d->kolom; j++)
        {
            printf(" %c%d  |", 'A' + i, j + 1);
        }
        printf("\n   +");
        for (int j = 0; j < d->kolom; j++)
            printf("-----+");
    }
    printf("\n");

    for (int i = 0; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            Ruangan *r = &d->grid[i][j];
            if (r->dokter != NULL)
            {
                // Label ruangan, misalnya A1
                printf("\n============ %c%d ============\n", 'A' + i, j + 1);
                printf("Kapasitas  : %d\n", d->kapasitas_ruangan);
                printf("Dokter     : %s\n", r->dokter->data->username);

                // Pasien di dalam ruangan
                printf("Pasien di dalam ruangan:\n");
                if (r->pasien.size == 0)
                {
                    printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
                }
                else
                {
                    Queue pasien_diruangan;
                    createQueue(&pasien_diruangan);
                    copyQueue(r->pasien, &pasien_diruangan);
                    int posisi = 1;
                    while (!isQueueEmpty(&pasien_diruangan))
                    {
                        int id_pasien = dequeue(&pasien_diruangan);
                        int indeks_pasien = searchPasienById(db_pasien, id_pasien);
                        if (indeks_pasien == IDX_UNDEFF)
                        {
                            printf("%d. -\n", posisi);
                        }
                        else
                        {
                            printf("%d. %s\n", posisi, db_pasien->pasien[indeks_pasien].data->username);
                        }
                        posisi++;
                    }
                }

                // Antrian pasien
                printf("Pasien di antrian:\n");
                if (r->antrian.size == 0)
                {
                    printf("  Tidak ada pasien di antrian saat ini.\n");
                }
                else
                {
                    Queue pasien_diluar;
                    createQueue(&pasien_diluar);
                    copyQueue(r->antrian, &pasien_diluar);
                    int posisi = 1;
                    while (!isQueueEmpty(&pasien_diluar))
                    {
                        int id_pasien = dequeue(&pasien_diluar);
                        int indeks_pasien = searchPasienById(db_pasien, id_pasien);
                        if (indeks_pasien == IDX_UNDEFF)
                        {
                            printf("%d. -\n", posisi);
                        }
                        else
                        {
                            printf("%d. %s\n", posisi, db_pasien->pasien[indeks_pasien].data->username);
                        }
                        posisi++;
                    }
                }
            }
        }
    }
    printf("------------------------------------------------------------\n");
}

/*
 * I.S. : User dengan role manager sudah login dan denah rumah sakit beserta database dokter tersedia.
 * F.S. : Ukuran denah rumah sakit berhasil diubah jika semua ruangan di luar ukuran baru kosong dari dokter.
 * Proses : Mengubah ukuran denah ruangan rumah sakit dengan memindahkan data ruangan lama ke denah baru, hanya dapat dilakukan oleh manager.
 */
void ubahDenah(Denah *d, DatabaseDokter *db_dokter, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    int baris_baru, kolom_baru;
    printf("Masukkan ukuran denah <baris> <kolom> (conth. 3 4): ");
    scanf("%d %d", &baris_baru, &kolom_baru);

    if (baris_baru < 0 || kolom_baru < 0 || baris_baru > 26)
    {
        printf("\nUkuran denah yang dimasukkan tidak valid!\n");
        printf("Batas ukuran:\n");
        printf("0 <= baris <= 26\n");
        printf("kolom >= 0:\n");
        return;
    }

    if (baris_baru == d->baris && kolom_baru == d->kolom)
    {
        printf("\nUkuran denah yang dimasukkan sama dengan ukuran denah saat ini! Tidak ada perubahan yang dilakukan.\n");
        return;
    }

    for (int i = baris_baru; i < d->baris; i++)
    {
        for (int j = 0; j < d->kolom; j++)
        {
            if (d->grid[i][j].dokter != NULL)
            {
                printf("\nTidak dapat mengubah ukuran denah. Ruangan %c%d masih ditempati oleh Dr. %s. Silakan pindahkan dokter terlebih dahulu.\n", 'A' + i, j + 1, d->grid[i][j].dokter->data->username);
                return;
            }
        }
    }
    for (int i = 0; i < baris_baru; i++)
    {
        for (int j = kolom_baru; j < d->kolom; j++)
        {
            if (d->grid[i][j].dokter != NULL)
            {
                printf("\nTidak dapat mengubah ukuran denah. Ruangan %c%d masih ditempati oleh Dr. %s. Silakan pindahkan dokter terlebih dahulu.\n", 'A' + i, j + 1, d->grid[i][j].dokter->data->username);
                return;
            }
        }
    }

    Ruangan **grid_baru = malloc(sizeof(Ruangan *) * baris_baru);
    for (int i = 0; i < baris_baru; i++)
    {
        grid_baru[i] = malloc(sizeof(Ruangan) * kolom_baru);
        for (int j = 0; j < kolom_baru; j++)
        {
            if (i < d->baris && j < d->kolom)
            {
                grid_baru[i][j] = d->grid[i][j];
            }
            else
            {
                grid_baru[i][j].dokter = NULL;
                createQueue(&grid_baru[i][j].pasien);
                createQueue(&grid_baru[i][j].antrian);
            }
        }
    }
    for (int i = 0; i < d->baris; i++)
        free(d->grid[i]);
    free(d->grid);

    d->grid = grid_baru;
    d->baris = baris_baru;
    d->kolom = kolom_baru;

    printf("\nDenah rumah sakit berhasil diubah menjadi %d baris dan %d kolom.\n", baris_baru, kolom_baru);
}

/*
 * I.S. : User dengan role manager sudah login dan denah rumah sakit beserta posisi dokter sudah terdefinisi.
 * F.S. : Dokter dan antriannya berhasil dipindahkan dari ruangan asal ke ruangan tujuan jika validasi terpenuhi.
 * Proses : Memindahkan dokter dan antrian pasien dari satu ruangan ke ruangan lain di denah, hanya dapat dilakukan oleh manager.
 */
void pindahDokter(Denah *d, Pengguna *current_user, boolean *status_login)
{
    if (!validasiAkses(current_user, status_login, "manager"))
    {
        return;
    }

    char asal[10], tujuan[10];
    int row_asal, col_asal, row_tujuan, col_tujuan;
    do
    {
        printf("Masukkan kode ruangan asal (contoh: A1): ");
        scanf("%s", asal);
        row_asal = asal[0] - 'A';
        col_asal = atoi(&asal[1]) - 1;
        if (row_asal < 0 || row_asal >= d->baris || col_asal < 0 || col_asal >= d->kolom)
        {
            printf("Kode ruangan asal tidak valid. Silakan masukkan ulang.\n\n");
        }
    } while (row_asal < 0 || row_asal >= d->baris || col_asal < 0 || col_asal >= d->kolom);
    do
    {
        printf("Masukkan kode ruangan tujuan (contoh: B2): ");
        scanf("%s", tujuan);
        row_tujuan = tujuan[0] - 'A';
        col_tujuan = atoi(&tujuan[1]) - 1;
        if (row_tujuan < 0 || row_tujuan >= d->baris || col_tujuan < 0 || col_tujuan >= d->kolom)
        {
            printf("Kode ruangan tujuan tidak valid. Silakan masukkan ulang.\n");
        }
    } while (row_tujuan < 0 || row_tujuan >= d->baris || col_tujuan < 0 || col_tujuan >= d->kolom);

    if (d->grid[row_asal][col_asal].dokter == NULL)
    {
        printf("Pemindahan gagal. Ruangan %s Kosong.\n", asal);
        return;
    }
    if (d->grid[row_tujuan][col_tujuan].dokter != NULL)
    {
        printf("Pemindahan gagal. Ruangan %s Sudah ditempati.\n", tujuan);
        return;
    }

    d->grid[row_tujuan][col_tujuan].dokter = d->grid[row_asal][col_asal].dokter;
    d->grid[row_asal][col_asal].dokter = NULL;
    d->grid[row_tujuan][col_tujuan].dokter->ruang = row_tujuan * d->kolom + col_tujuan;

    copyQueue(d->grid[row_asal][col_asal].pasien, &d->grid[row_tujuan][col_tujuan].pasien);
    createQueue(&d->grid[row_asal][col_asal].pasien);

    copyQueue(d->grid[row_asal][col_asal].antrian, &d->grid[row_tujuan][col_tujuan].antrian);
    createQueue(&d->grid[row_asal][col_asal].antrian);

    printf("Dr. %s berhasil dipindahkan dari ruangan %s ke ruangan %s.\n", d->grid[row_tujuan][col_tujuan].dokter->data->username, asal, tujuan);
}