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
void lihatSeluruhAntrian(Denah d, DatabasePengguna db_pengguna, DatabasePasien db_pasien, Pengguna *current_user)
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
                Ruangan r = d.grid[i][j];
                if (r.dokter != NULL)
                {
                    // Label ruangan, misalnya A1
                    printf("\n============ %c%d ============\n", 'A' + i, j + 1);
                    printf("Kapasitas  : %d\n", d.kapasitas_ruangan);
                    printf("Dokter     : %s\n", r.dokter->data->username);

                    // Pasien di dalam ruangan
                    printf("Pasien di dalam ruangan:\n");
                    if (r.pasien.size == 0)
                    {
                        printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
                    }
                    else
                    {

                        Queue pasien_diruangan;
                        createQueue(&pasien_diruangan);
                        copyQueue(r.pasien, &pasien_diruangan);
                        int posisi = 1;
                        while (!isQueueEmpty(&pasien_diruangan))
                        {
                            int id_pasien = dequeue(&pasien_diruangan);
                            int indeks_pasien = searchPasienById(&db_pasien, id_pasien);
                            if (indeks_pasien == IDX_UNDEFF)
                            {
                                printf("%d. -\n", posisi);
                            }
                            else
                            {
                                printf("%d. %s\n", posisi, db_pasien.pasien[indeks_pasien].data->username);
                            }
                            posisi++;
                        }
                    }

                    // Antrian pasien
                    printf("Pasien di antrian:\n");
                    if (r.antrian.size == 0)
                    {
                        printf("  Tidak ada pasien di antrian saat ini.\n");
                    }
                    else
                    {
                        Queue pasien_diluar;
                        createQueue(&pasien_diluar);
                        copyQueue(r.antrian, &pasien_diluar);
                        int posisi = 1;
                        while (!isQueueEmpty(&pasien_diluar))
                        {
                            int id_pasien = dequeue(&pasien_diluar);
                            int indeks_pasien = searchPasienById(&db_pasien, id_pasien);
                            if (indeks_pasien == IDX_UNDEFF)
                            {
                                printf("%d. -\n", posisi);
                            }
                            else
                            {
                                printf("%d. %s\n", posisi, db_pasien.pasien[indeks_pasien].data->username);
                            }
                            posisi++;
                        }
                    }
                }
            }
        }
    }
    printf("------------------------------------------------------------\n");
}
